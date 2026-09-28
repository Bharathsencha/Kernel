#ifndef IO_H
#define IO_H

#include "types.h"

// Assembly port I/O functions implemented in src/cpu/io.asm
extern void     outb(uint16_t port, uint8_t val);
extern uint8_t  inb(uint16_t port);
extern void     outw(uint16_t port, uint16_t val);
extern uint16_t inw(uint16_t port);
extern void     io_wait(void);

#endif // IO_H
