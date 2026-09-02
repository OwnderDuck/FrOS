[bits 64]
extern irqHandler

section .text

%macro INTRSTUB_NO_ERR 1
global interruptStub_%1
interruptStub_%1:
    push qword 0
    push qword %1
    jmp commonInterruptHandler
%endmacro

%macro INTRSTUB_ERR 1
global interruptStub_%1
interruptStub_%1:
    push qword %1
    jmp commonInterruptHandler
%endmacro

%assign i 0
%rep 256
    %if i==8||(i>=10&&i<=14)||i==17||i==21||i==29||i==30
        INTRSTUB_ERR i
    %else
        INTRSTUB_NO_ERR i
    %endif
%assign i i+1
%endrep
commonInterruptHandler:
    push rax
    push rcx
    push rdx
    push rsi
    push rdi
    push r8
    push r9
    push r10
    push r11
    push rbx
    push rbp
    push r12
    push r13
    push r14
    push r15

    mov rcx,rsp

    mov rbp,rsp
    and rsp,-16
    sub rsp,32

    call irqHandler

    mov rsp,rbp

    pop r15
    pop r14
    pop r13
    pop r12
    pop rbp
    pop rbx
    pop r11
    pop r10
    pop r9
    pop r8
    pop rdi
    pop rsi
    pop rdx
    pop rcx
    pop rax

    add rsp,16
    iretq

section .data
align 8
global interruptStubs
interruptStubs:
%assign i 0
%rep 256
    dq interruptStub_%+i
%assign i i+1
%endrep