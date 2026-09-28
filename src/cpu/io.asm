section .text

global outb
global inb
global outw
global inw
global io_wait

; void outb(uint16_t port, uint8_t val);
outb:
    mov edx, [esp + 4]    ; port
    mov al,  [esp + 8]    ; val
    out dx, al
    ret

; uint8_t inb(uint16_t port);
inb:
    mov edx, [esp + 4]    ; port
    in  al, dx
    movzx eax, al         ; Zero-extend AL to EAX without partial register stall
    ret

; void outw(uint16_t port, uint16_t val);
outw:
    mov edx, [esp + 4]    ; port
    mov ax,  [esp + 8]    ; val
    out dx, ax
    ret

; uint16_t inw(uint16_t port);
inw:
    mov edx, [esp + 4]    ; port
    in  ax, dx
    movzx eax, ax         ; Zero-extend AX to EAX
    ret

; void io_wait(void);
io_wait:
    out 0x80, al          ; I/O cycle delay to port 0x80
    ret

section .note.GNU-stack noalloc noexec nowrite progbits
