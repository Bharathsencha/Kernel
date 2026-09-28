CC = gcc
AS = nasm
LD = ld

CFLAGS = -m32 -nostdlib -nostdinc -fno-builtin -fno-stack-protector -fno-pic -fno-pie \
         -O2 -march=i686 -fomit-frame-pointer -fno-asynchronous-unwind-tables \
         -ffunction-sections -fdata-sections \
         -fno-strict-aliasing -fno-delete-null-pointer-checks -fno-common \
         -mgeneral-regs-only -falign-functions=16 -falign-loops=16 \
         -Wall -Wextra -Isrc/include -Isrc/drivers -Isrc/cpu
ASFLAGS = -f elf32 -Ox
LDFLAGS = -m elf_i386 -T linker.ld -nostdlib -z noexecstack --gc-sections --print-memory-usage

BUILD_DIR = build
SRC_DIR = src

# Source files
C_SRCS = $(wildcard $(SRC_DIR)/*/*.c)
ASM_SRCS = $(wildcard $(SRC_DIR)/*/*.asm)

# Object files
OBJS = $(patsubst $(SRC_DIR)/%.asm, $(BUILD_DIR)/%.o, $(ASM_SRCS)) \
       $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(C_SRCS))

TARGET = myos.bin
ISO = myos.iso

.PHONY: all clean iso run run-iso run-curses test-gdt check

all: $(TARGET)

$(TARGET): $(OBJS) linker.ld
	@mkdir -p $(BUILD_DIR)
	$(LD) $(LDFLAGS) -o $@ $(OBJS)
	@echo "[+] Successfully built $(TARGET)"

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.asm
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) $< -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

check: $(TARGET)
	@if grub-file --is-x86-multiboot $(TARGET); then \
		echo "[+] Multiboot check passed!"; \
	else \
		echo "[-] Multiboot check FAILED!"; \
		exit 1; \
	fi

iso: $(TARGET) grub.cfg
	@mkdir -p isodir/boot/grub
	@cp $(TARGET) isodir/boot/$(TARGET)
	@cp grub.cfg isodir/boot/grub/grub.cfg
	@grub-mkrescue -o $(ISO) isodir 2>/dev/null
	@rm -rf isodir
	@echo "[+] Successfully built bootable $(ISO)"

run: $(TARGET)
	qemu-system-i386 -kernel $(TARGET)

run-iso: iso
	qemu-system-i386 -cdrom $(ISO)

run-curses: $(TARGET)
	qemu-system-i386 -kernel $(TARGET) -display curses

test-gdt: $(TARGET)
	@echo "[*] Querying QEMU CPU registers and GDT table..."
	@(sleep 0.5; echo "info registers"; sleep 0.2; echo "quit") | qemu-system-i386 -kernel $(TARGET) -display none -monitor stdio | grep -E "CS =|DS =|SS =|ES =|FS =|GS =|GDT="
	@echo "[+] GDT Verification complete!"

clean:
	rm -rf $(BUILD_DIR) isodir $(TARGET) $(ISO)
	@echo "[+] Cleaned build artifacts"
