cmake_minimum_required(VERSION 3.20)

set(CMAKE_C_COMPILER clang)
set(CMAKE_ASM_NASM_COMPILER nasm)
set(CMAKE_ASM_NASM_OBJECT_FORMAT win64)

project(FrOS C ASM_NASM)

file(GLOB_RECURSE CSRCS "*/*.c")
file(GLOB_RECURSE ASMS  "*/*.asm")
list(FILTER CSRCS EXCLUDE REGEX ".*/cmake-build-debug/.*")

include_directories(.)
include_directories(/usr/include/efi /usr/include/efi/x86_64 /usr/include/efi/protocol)

add_compile_options("$<$<COMPILE_LANGUAGE:C>:-target;x86_64-unknown-windows;-ffreestanding;-fno-stack-protector;-fshort-wchar;-mno-sse;-O2>")

add_executable(FrOS ${CSRCS} ${ASMS})

set_target_properties(FrOS PROPERTIES
        OUTPUT_NAME "FrOS"
        SUFFIX ".efi"
        LINK_FLAGS "-target x86_64-unknown-windows -fuse-ld=lld -nostdlib -Wl,/entry:efiMain -Wl,/subsystem:efi_application"
)

set(ESP_DIR "${CMAKE_SOURCE_DIR}/esp")

add_custom_command(TARGET FrOS POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory
        "${ESP_DIR}/EFI/BOOT"
        COMMAND ${CMAKE_COMMAND} -E copy
        "$<TARGET_FILE:FrOS>"
        "${ESP_DIR}/EFI/BOOT/BOOTX64.EFI"
        COMMENT "Deploying FrOS to esp"
)
