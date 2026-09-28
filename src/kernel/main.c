#include "types.h"
#include "vga.h"
#include "gdt.h"

#define MULTIBOOT_BOOTLOADER_MAGIC 0x2BADB002

void print_banner(void) {
    vga_set_color(VGA_COLOR_LIGHT_CYAN, VGA_COLOR_BLACK);
    vga_puts("  __  __ _       _   _  __                    _ \n");
    vga_puts(" |  \\/  (_)_ __ (_) | |/ /___ _ __ _ __   ___| |\n");
    vga_puts(" | |\\/| | | '_ \\| | | ' // _ \\ '__| '_ \\ / _ \\ |\n");
    vga_puts(" | |  | | | | | | | | . \\  __/ |  | | | |  __/ |\n");
    vga_puts(" |_|  |_|_|_| |_|_| |_|\\_\\___|_|  |_| |_|\\___|_|\n\n");
}

void kernel_main(uint32_t magic, uint32_t multiboot_addr) {
    // Initialize VGA text mode screen
    vga_init();

    // Display ASCII banner
    print_banner();

    // Check Multiboot magic
    if (magic == MULTIBOOT_BOOTLOADER_MAGIC) {
        vga_set_color(VGA_COLOR_LIGHT_GREEN, VGA_COLOR_BLACK);
        vga_printf("[ OK ] Booted via Multiboot-compliant bootloader (GRUB)\n");
    } else {
        vga_set_color(VGA_COLOR_LIGHT_RED, VGA_COLOR_BLACK);
        vga_printf("[WARN] Invalid Multiboot magic: %x (expected %x)\n", magic, MULTIBOOT_BOOTLOADER_MAGIC);
    }

    vga_set_color(VGA_COLOR_WHITE, VGA_COLOR_BLACK);
    vga_printf("[INFO] Multiboot info structure at: %p\n", multiboot_addr);
    vga_printf("[INFO] Video Memory mapped at: %p (80x25 text mode)\n\n", VGA_MEMORY);

    // Initialize GDT (Milestone 1)
    gdt_init();
    vga_set_color(VGA_COLOR_LIGHT_GREEN, VGA_COLOR_BLACK);
    vga_printf("[ OK ] GDT initialized & flushed (CS: 0x%x, DS: 0x%x)\n\n", KERNEL_CODE_SEGMENT, KERNEL_DATA_SEGMENT);

    // Welcome message
    vga_set_color(VGA_COLOR_LIGHT_MAGENTA, VGA_COLOR_BLACK);
    vga_puts("  Hello, World! Welcome to Mini Kernel!\n");
    // Color palette showcase
    vga_set_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK);
    vga_puts("Color Test: ");
    for (int i = 0; i < 16; i++) {
        vga_set_color((vga_color_t)i, VGA_COLOR_BLACK);
        vga_putc('#');
    }
    vga_puts("\n\n");

    // Set cursor color for idle state
    vga_set_color(VGA_COLOR_WHITE, VGA_COLOR_BLACK);
}
