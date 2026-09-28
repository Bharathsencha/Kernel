#include "vga.h"
#include "io.h"

// VGA text mode state
static size_t vga_row;
static size_t vga_column;
static uint8_t vga_color;
static volatile uint16_t* vga_buffer;

// VGA CRT Controller Ports
#define VGA_CRTC_INDEX_PORT 0x3D4
#define VGA_CRTC_DATA_PORT  0x3D5

void vga_enable_cursor(uint8_t cursor_start, uint8_t cursor_end) {
    outb(VGA_CRTC_INDEX_PORT, 0x0A);
    outb(VGA_CRTC_DATA_PORT, (inb(VGA_CRTC_DATA_PORT) & 0xC0) | cursor_start);

    outb(VGA_CRTC_INDEX_PORT, 0x0B);
    outb(VGA_CRTC_DATA_PORT, (inb(VGA_CRTC_DATA_PORT) & 0xE0) | cursor_end);
}

void vga_disable_cursor(void) {
    outb(VGA_CRTC_INDEX_PORT, 0x0A);
    outb(VGA_CRTC_DATA_PORT, 0x20);
}

void vga_update_cursor(uint8_t x, uint8_t y) {
    uint16_t pos = y * VGA_WIDTH + x;

    outb(VGA_CRTC_INDEX_PORT, 0x0F);
    outb(VGA_CRTC_DATA_PORT, (uint8_t)(pos & 0xFF));
    outb(VGA_CRTC_INDEX_PORT, 0x0E);
    outb(VGA_CRTC_DATA_PORT, (uint8_t)((pos >> 8) & 0xFF));
}

void vga_set_color(vga_color_t fg, vga_color_t bg) {
    vga_color = vga_entry_color(fg, bg);
}

void vga_clear(void) {
    uint16_t blank = vga_entry(' ', vga_color);
    vga_fast_clear(blank);
    vga_row = 0;
    vga_column = 0;
    vga_update_cursor(0, 0);
}

void vga_init(void) {
    vga_row = 0;
    vga_column = 0;
    vga_color = vga_entry_color(VGA_COLOR_WHITE, VGA_COLOR_BLACK);
    vga_buffer = VGA_MEMORY;
    vga_clear();
    vga_enable_cursor(14, 15);
}

void vga_scroll(void) {
    uint16_t blank = vga_entry(' ', vga_color);
    vga_fast_scroll(blank);
    vga_row = VGA_HEIGHT - 1;
}

// Fast internal character renderer without hardware I/O cursor updates
static inline void vga_putc_raw(char c) {
    if (c == '\n') {
        vga_column = 0;
        if (++vga_row >= VGA_HEIGHT) {
            vga_scroll();
        }
    } else if (c == '\r') {
        vga_column = 0;
    } else if (c == '\t') {
        size_t next_tab = (vga_column + 4) & ~3;
        while (vga_column < next_tab && vga_column < VGA_WIDTH) {
            vga_putc_raw(' ');
        }
    } else if (c == '\b') {
        if (vga_column > 0) {
            vga_column--;
            vga_buffer[vga_row * VGA_WIDTH + vga_column] = vga_entry(' ', vga_color);
        }
    } else {
        const size_t index = vga_row * VGA_WIDTH + vga_column;
        vga_buffer[index] = vga_entry((unsigned char)c, vga_color);
        if (++vga_column >= VGA_WIDTH) {
            vga_column = 0;
            if (++vga_row >= VGA_HEIGHT) {
                vga_scroll();
            }
        }
    }
}

void vga_putc(char c) {
    vga_putc_raw(c);
    vga_update_cursor((uint8_t)vga_column, (uint8_t)vga_row);
}

void vga_puts(const char* str) {
    if (!str) return;
    while (*str) {
        vga_putc_raw(*str++);
    }
    vga_update_cursor((uint8_t)vga_column, (uint8_t)vga_row);
}

static void vga_put_hex_raw(uint32_t val) {
    const char hex_digits[] = "0123456789ABCDEF";
    vga_putc_raw('0');
    vga_putc_raw('x');
    for (int i = 28; i >= 0; i -= 4) {
        uint8_t nibble = (val >> i) & 0x0F;
        vga_putc_raw(hex_digits[nibble]);
    }
}

void vga_put_hex(uint32_t val) {
    vga_put_hex_raw(val);
    vga_update_cursor((uint8_t)vga_column, (uint8_t)vga_row);
}

static void vga_put_dec_raw(int32_t val) {
    if (val == 0) {
        vga_putc_raw('0');
        return;
    }

    if (val < 0) {
        vga_putc_raw('-');
        val = -val;
    }

    char buffer[12];
    int i = 0;
    while (val > 0) {
        buffer[i++] = '0' + (val % 10);
        val /= 10;
    }

    for (int j = i - 1; j >= 0; j--) {
        vga_putc_raw(buffer[j]);
    }
}

void vga_put_dec(int32_t val) {
    vga_put_dec_raw(val);
    vga_update_cursor((uint8_t)vga_column, (uint8_t)vga_row);
}

// Builtin va_list helper for freestanding printf
typedef __builtin_va_list va_list;
#define va_start(ap, last) __builtin_va_start(ap, last)
#define va_arg(ap, type)   __builtin_va_arg(ap, type)
#define va_end(ap)         __builtin_va_end(ap)

void vga_printf(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);

    for (size_t i = 0; fmt[i] != '\0'; i++) {
        if (fmt[i] == '%' && fmt[i + 1] != '\0') {
            i++;
            switch (fmt[i]) {
                case 'c': {
                    char c = (char)va_arg(args, int);
                    vga_putc_raw(c);
                    break;
                }
                case 's': {
                    const char* s = va_arg(args, const char*);
                    if (!s) s = "(null)";
                    while (*s) {
                        vga_putc_raw(*s++);
                    }
                    break;
                }
                case 'd':
                case 'i': {
                    int32_t d = va_arg(args, int32_t);
                    vga_put_dec_raw(d);
                    break;
                }
                case 'x':
                case 'p': {
                    uint32_t x = va_arg(args, uint32_t);
                    vga_put_hex_raw(x);
                    break;
                }
                case '%': {
                    vga_putc_raw('%');
                    break;
                }
                default: {
                    vga_putc_raw('%');
                    vga_putc_raw(fmt[i]);
                    break;
                }
            }
        } else {
            vga_putc_raw(fmt[i]);
        }
    }

    va_end(args);
    vga_update_cursor((uint8_t)vga_column, (uint8_t)vga_row);
}
