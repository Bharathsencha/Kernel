#ifndef VGA_H
#define VGA_H

#include "types.h"

// VGA text mode dimensions
#define VGA_WIDTH  80
#define VGA_HEIGHT 25
#define VGA_MEMORY ((volatile uint16_t*)0xB8000)

// Standard 16 VGA colors
typedef enum {
    VGA_COLOR_BLACK         = 0,
    VGA_COLOR_BLUE          = 1,
    VGA_COLOR_GREEN         = 2,
    VGA_COLOR_CYAN          = 3,
    VGA_COLOR_RED           = 4,
    VGA_COLOR_MAGENTA       = 5,
    VGA_COLOR_BROWN         = 6,
    VGA_COLOR_LIGHT_GREY    = 7,
    VGA_COLOR_DARK_GREY     = 8,
    VGA_COLOR_LIGHT_BLUE    = 9,
    VGA_COLOR_LIGHT_GREEN   = 10,
    VGA_COLOR_LIGHT_CYAN    = 11,
    VGA_COLOR_LIGHT_RED     = 12,
    VGA_COLOR_LIGHT_MAGENTA = 13,
    VGA_COLOR_LIGHT_BROWN   = 14,
    VGA_COLOR_YELLOW        = 14,
    VGA_COLOR_WHITE         = 15
} vga_color_t;

// Combine foreground and background into attribute byte
static inline uint8_t vga_entry_color(vga_color_t fg, vga_color_t bg) {
    return fg | (bg << 4);
}

// Combine character and color attribute into 16-bit video memory entry
static inline uint16_t vga_entry(unsigned char uc, uint8_t color) {
    return (uint16_t)uc | ((uint16_t)color << 8);
}

// Function prototypes
void vga_init(void);
void vga_set_color(vga_color_t fg, vga_color_t bg);
void vga_clear(void);
void vga_scroll(void);
void vga_update_cursor(uint8_t x, uint8_t y);
void vga_enable_cursor(uint8_t cursor_start, uint8_t cursor_end);
void vga_disable_cursor(void);
void vga_putc(char c);
void vga_puts(const char* str);
void vga_put_hex(uint32_t val);
void vga_put_dec(int32_t val);
void vga_printf(const char* fmt, ...);

// Assembly-accelerated routines (implemented in vga_asm.asm)
extern void vga_fast_clear(uint16_t blank_entry);
extern void vga_fast_scroll(uint16_t blank_entry);

#endif // VGA_H
