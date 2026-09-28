# Mini Kernel

A lightweight, freestanding 32-bit x86 operating system kernel written in C and x86 Assembly (NASM). It boots using GRUB, configures CPU segmentation via a custom Global Descriptor Table (GDT), and provides a hardware-accelerated VGA text mode display.

---

## Core

- **Multiboot Bootloader Entry** — A clean assembly bootstrap (`boot.asm`) compliant with Multiboot 1 that sets up a 16 KiB kernel stack and jumps into C code.
- **Global Descriptor Table (GDT)** — A compile-time assembly GDT (`gdt.asm`) setting up a flat 4GB memory model for kernel and user modes, flushing segment registers (`CS`, `DS`, `SS`, `ES`, `FS`, `GS`) with a far jump.
- **VGA Text Mode Driver** — An 80x25 character display driver (`0xB8000`) supporting:
  - 16 colors (foreground and background)
  - Hardware cursor control via CRT ports
  - Fast screen clearing and scrolling using 32-bit assembly string instructions (`rep stosd` / `rep movsd`)
  - Formatted text printing (`vga_printf`)
- **Port I/O Subsystem** — Assembly functions (`outb`, `inb`, `outw`, `inw`, `io_wait`) for low-level hardware communication.
- **Build System** — An optimized Makefile that compiles with GCC and NASM, creates bootable ISO images with `grub-mkrescue`, and runs in QEMU.

---

## Project Structure

```
Kernel/
├── Makefile                # Build system and commands
├── linker.ld               # Linker script (loads kernel at 1MB physical RAM)
├── grub.cfg                # GRUB boot menu configuration
├── README.md               # Project documentation
├── LICENSE                 # GNU General Public License v3.0
└── src/
    ├── boot/
    │   └── boot.asm        # Multiboot header and kernel entrypoint
    ├── cpu/
    │   ├── gdt.asm         # GDT table and segment reload
    │   ├── gdt.h           # Segment selector definitions
    │   └── io.asm          # Hardware port I/O routines
    ├── drivers/
    │   ├── vga_asm.asm     # 32-bit fast clear & scroll routines
    │   ├── vga.c           # VGA console logic and formatted printing
    │   └── vga.h           # VGA driver header
    ├── include/
    │   ├── types.h         # Standard integer types (uint8_t, uint32_t, etc.)
    │   └── io.h            # Port I/O C declarations
    └── kernel/
        └── main.c          # Kernel main entry and startup banner
```

---

## Prerequisites

You need the following tools installed:
- `gcc` (with 32-bit support)
- `nasm`
- `qemu-system-i386`
- `grub-mkrescue` and `xorriso` (for ISO creation)
- `make`

---

## How to Build and Run

### 1. Build the Kernel
```bash
make
```

### 2. Run in QEMU
```bash
make run
```

### 3. Build a Bootable ISO
```bash
make iso
```

### 4. Run the Bootable ISO
```bash
make run-iso
```

### 5. Verify GDT Hardware State
```bash
make test-gdt
```

### 6. Clean Build Files
```bash
make clean
```

---

## License

This project is licensed under the **GNU General Public License v3.0 (GPLv3)**.

```
Copyright (C) 2026 Mini Kernel Developers

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program. If not, see <https://www.gnu.org/licenses/>.
```
