#include <efi.h>
#include "common/type.h"

extern void kernelMain(BootInfo* info);
static EFI_GUID gopGuid=EFI_GRAPHICS_OUTPUT_PROTOCOL_GUID;
EFI_STATUS efiMain(EFI_HANDLE ImageHandle,EFI_SYSTEM_TABLE *SystemTable) {
    EFI_GRAPHICS_OUTPUT_PROTOCOL *gop;
    EFI_STATUS status = SystemTable->BootServices->LocateProtocol(&gopGuid,NULL,(VOID **)&gop);
    if (EFI_ERROR(status)) {return status;}
    SystemTable->ConOut->OutputString(
        SystemTable->ConOut,
        L"Hello UEFI. I'm bootloader.\r\n"
    );

    BootInfo info;
    info.fbBase=(uint32_t *)gop->Mode->FrameBufferBase;
    info.width =gop->Mode->Info->HorizontalResolution;
    info.height=gop->Mode->Info->VerticalResolution;
    info.pps   =gop->Mode->Info->PixelsPerScanLine;
    UINTN MemoryMapSize=0;
    EFI_MEMORY_DESCRIPTOR* MemoryMap=NULL;
    UINTN MapKey;
    UINTN DescriptorSize;
    UINT32 DescriptorVersion;

    SystemTable->ConOut->OutputString(
        SystemTable->ConOut,
        L"Bye UEFI.\n"
    );

    // 1 return EFI_BUFFER_TOO_SMALL
    SystemTable->BootServices->GetMemoryMap(&MemoryMapSize,NULL,&MapKey,&DescriptorSize,&DescriptorVersion);
    MemoryMapSize+=2*DescriptorSize;
    SystemTable->BootServices->AllocatePool(EfiLoaderData,MemoryMapSize,(VOID**)&MemoryMap);
    // 2
    status = SystemTable->BootServices->GetMemoryMap(&MemoryMapSize,MemoryMap,&MapKey,&DescriptorSize,&DescriptorVersion);

    if (!EFI_ERROR(status)) {
        info.memoryMap     =(void*)MemoryMap;
        info.mapSize       =MemoryMapSize;
        info.descriptorSize=DescriptorSize;

        status = SystemTable->BootServices->ExitBootServices(ImageHandle,MapKey);
        if (!EFI_ERROR(status)) {
            kernelMain(&info);
        }
    }
    return status;
}