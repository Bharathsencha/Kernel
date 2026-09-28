; Multiboot 1 Header constants
MB_ALIGN     equ  1 << 0                   ; Align loaded modules on page boundaries
MB_MEMINFO   equ  1 << 1                   ; Provide memory map
MB_FLAGS     equ  MB_ALIGN | MB_MEMINFO    ; Multiboot 'flag' field
MB_MAGIC     equ  0x1BADB002               ; 'magic number' lets bootloader find header
MB_CHECKSUM  equ -(MB_MAGIC + MB_FLAGS)    ; Checksum required: magic + flags + checksum = 0

; Multiboot section placed early in binary by linker
section .multiboot
align 4
    dd MB_MAGIC
    dd MB_FLAGS
    dd MB_CHECKSUM

; Reserve 16 KiB stack in BSS
section .bss
align 16
stack_bottom:
    resb 16384                             ; 16 KiB
stack_top:

; Kernel entry point
section .text
global _start
extern kernel_main

_start:
    ; Set up the stack pointer aligned to 16 bytes
    mov esp, stack_top
    and esp, -16

    ; Reset EFLAGS
    push 0
    popf

    ; Save Multiboot registers in safe registers
    mov esi, ebx                           ; Multiboot info structure pointer
    mov edi, eax                           ; Multiboot magic value (0x2BADB002)

    ; Push arguments for kernel_main(uint32_t magic, uint32_t addr)
    ; Push 8 bytes of padding/arguments to maintain 16-byte stack alignment
    push esi                               ; addr
    push edi                               ; magic

    ; Call kernel main entry point
    call kernel_main

    ; If kernel_main returns, disable interrupts and halt
    cli
.hang:
    hlt
    jmp .hang

section .note.GNU-stack noalloc noexec nowrite progbits
