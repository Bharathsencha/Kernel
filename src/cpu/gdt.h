#ifndef GDT_H
#define GDT_H

#include "types.h"

// Segment selectors matching compile-time GDT in gdt.asm
#define KERNEL_CODE_SEGMENT 0x08
#define KERNEL_DATA_SEGMENT 0x10
#define USER_CODE_SEGMENT   0x18
#define USER_DATA_SEGMENT   0x20

// Initialize GDT and reload segment registers (implemented in gdt.asm)
extern void gdt_init(void);

#endif // GDT_H
