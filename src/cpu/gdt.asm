section .data
align 8

; Compile-time Global Descriptor Table (GDT)
gdt_start:
    ; 0x00: Null Descriptor (mandatory 8 zero bytes)
    dq 0x0000000000000000

    ; 0x08: Kernel Mode Code Segment (4GB, Ring 0, Executable/Readable)
    ; Limit: 0xFFFFF, Base: 0x00000000, Access: 0x9A, Granularity: 0xCF
    dw 0xFFFF       ; Limit [0:15]
    dw 0x0000       ; Base [0:15]
    db 0x00         ; Base [16:23]
    db 10011010b    ; Access: Present(1) | Ring 0(00) | S(1) | Executable(1) | DC(0) | RW(1) | Ac(0)
    db 11001111b    ; Granularity: 4KB(1) | 32-bit(1) | 64-bit(0) | AVL(0) | Limit [16:19] (0xF)
    db 0x00         ; Base [24:31]

    ; 0x10: Kernel Mode Data Segment (4GB, Ring 0, Read/Write)
    ; Limit: 0xFFFFF, Base: 0x00000000, Access: 0x92, Granularity: 0xCF
    dw 0xFFFF       ; Limit [0:15]
    dw 0x0000       ; Base [0:15]
    db 0x00         ; Base [16:23]
    db 10010010b    ; Access: Present(1) | Ring 0(00) | S(1) | Executable(0) | DC(0) | RW(1) | Ac(0)
    db 11001111b    ; Granularity: 4KB(1) | 32-bit(1) | 64-bit(0) | AVL(0) | Limit [16:19] (0xF)
    db 0x00         ; Base [24:31]

    ; 0x18: User Mode Code Segment (4GB, Ring 3, Executable/Readable)
    ; Limit: 0xFFFFF, Base: 0x00000000, Access: 0xFA, Granularity: 0xCF
    dw 0xFFFF
    dw 0x0000
    db 0x00
    db 11111010b    ; Access: Present(1) | Ring 3(11) | S(1) | Executable(1) | DC(0) | RW(1) | Ac(0)
    db 11001111b
    db 0x00

    ; 0x20: User Mode Data Segment (4GB, Ring 3, Read/Write)
    ; Limit: 0xFFFFF, Base: 0x00000000, Access: 0xF2, Granularity: 0xCF
    dw 0xFFFF
    dw 0x0000
    db 0x00
    db 11110010b    ; Access: Present(1) | Ring 3(11) | S(1) | Executable(0) | DC(0) | RW(1) | Ac(0)
    db 11001111b
    db 0x00

gdt_end:

; GDT descriptor pointer for the LGDT instruction
align 4
gdt_descriptor:
    dw gdt_end - gdt_start - 1   ; Limit (Table size - 1)
    dd gdt_start                 ; Base address

section .text
global gdt_init

gdt_init:
    ; Load the GDTR register with the compile-time GDT pointer
    lgdt [gdt_descriptor]

    ; Perform a far jump to reload Code Segment (CS) with selector 0x08
    jmp 0x08:.reload_cs

.reload_cs:
    ; Reload Data Segment registers with Kernel Data selector 0x10
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
    ret

section .note.GNU-stack noalloc noexec nowrite progbits
