section .text

global vga_fast_clear
global vga_fast_scroll

VGA_MEMORY_BASE equ 0xB8000
VGA_COLS        equ 80
VGA_ROWS        equ 25

; void vga_fast_clear(uint16_t blank_entry);
; Uses 32-bit dword stosd (2 characters per CPU hardware cycle)
vga_fast_clear:
    push edi

    ; Duplicate the 16-bit (char + color) entry into both upper and lower 16 bits of EAX
    movzx eax, word [esp + 8]   ; EAX = 0x0000XXXX
    mov edx, eax
    shl eax, 16                 ; EAX = 0xXXXX0000
    or eax, edx                 ; EAX = 0xXXXXXXXX (2 cells)

    mov edi, VGA_MEMORY_BASE    ; Destination: start of VGA memory
    mov ecx, (VGA_COLS * VGA_ROWS) / 2  ; (80 * 25) / 2 = 1000 dwords
    cld                         ; Clear direction flag (forward)
    rep stosd                   ; Fill 2000 cells in 1000 32-bit dword operations

    pop edi
    ret

; void vga_fast_scroll(uint16_t blank_entry);
; Uses 32-bit dword movsd (2 characters per cycle) for ultra-fast screen scroll
vga_fast_scroll:
    push edi
    push esi

    ; 1. Shift rows 1..24 up to rows 0..23 using 32-bit dword transfers
    mov edi, VGA_MEMORY_BASE                    ; Destination: row 0
    mov esi, VGA_MEMORY_BASE + (VGA_COLS * 2)   ; Source: row 1 (160 bytes offset)
    mov ecx, (VGA_COLS * (VGA_ROWS - 1)) / 2    ; (80 * 24) / 2 = 960 dwords
    cld
    rep movsd                                   ; Copy 1920 cells in 960 32-bit transfers!

    ; 2. Clear the bottom row (row 24) with 32-bit dword transfers
    movzx eax, word [esp + 12]                  ; blank entry argument
    mov edx, eax
    shl eax, 16
    or eax, edx                                 ; EAX = duplicated 32-bit pattern

    mov ecx, VGA_COLS / 2                       ; 80 / 2 = 40 dwords
    rep stosd                                   ; Clear bottom row (EDI already points to row 24)

    pop esi
    pop edi
    ret

section .note.GNU-stack noalloc noexec nowrite progbits
