
# Build the final floppy image
.PHONY: all clean

all: main.img

main.img: loads/main.bin loads/stage2.bin
	dd if=/dev/zero of=$@ bs=512 count=2880
	dd if=loads/main.bin of=$@ bs=512 count=1 conv=notrunc
	dd if=loads/stage2.bin of=$@ bs=512 seek=1 conv=notrunc
	truncate -s 1440k $@

# Bootloader
loads/main.bin: bl.asm | loads
	nasm bl.asm -f bin -o $@

# Stage 2 and interrupt stubs
loads/stage2.o: stage2.asm | loads
	nasm -f elf32 $< -o $@

loads/isr.o: isr.asm | loads
	nasm -f elf32 $< -o $@

# Freestanding 32-bit kernel compiler flags
CFLAGS := -m32 -ffreestanding -fno-pie -fno-stack-protector -fno-builtin -Wall -Wextra

loads/kernel.o: kernel.c video.h idt.h keybord.h timer.h pmm.h | loads
	gcc $(CFLAGS) -c $< -o $@

loads/video.o: video.c video.h | loads
	gcc $(CFLAGS) -c $< -o $@

loads/idt.o: idt.c idt.h video.h pic.h timer.h keybord.h io.h | loads
	gcc $(CFLAGS) -c $< -o $@

loads/pic.o: pic.c pic.h io.h | loads
	gcc $(CFLAGS) -c $< -o $@

loads/timer.o: timer.c timer.h | loads
	gcc $(CFLAGS) -c $< -o $@

loads/keybord.o: keybord.c keybord.h video.h io.h cmd.h | loads
	gcc $(CFLAGS) -c $< -o $@

loads/cmd.o: cmd.c cmd.h video.h | loads
	gcc $(CFLAGS) -c $< -o $@

# Physical Memory Manager
loads/pmm.o: pmm.c pmm.h | loads
	gcc $(CFLAGS) -c $< -o $@

# Link all kernel components
loads/stage2.elf: loads/stage2.o loads/isr.o loads/kernel.o loads/idt.o loads/video.o loads/pic.o loads/timer.o loads/keybord.o loads/cmd.o loads/pmm.o
	ld -m elf_i386 -e start -Ttext 0x8000 -o $@ $^

# Convert ELF to a flat binary
loads/stage2.bin: loads/stage2.elf
	objcopy -O binary $< $@

# Create output directory
loads:
	mkdir -p loads

clean:
	rm -f loads/*.o loads/*.bin loads/*.elf main.img
