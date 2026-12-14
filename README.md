# MyOS

A hobby 32-bit x86 operating system built from scratch in C and NASM assembly. It boots from a hand-written bootloader, enters protected mode, handles interrupts, and drops you into a tiny shell.

> **Status:** paused after the Physical Memory Manager. Paging is the next planned step.

## What works

- 512-byte bootloader and stage 2 loader
- Protected mode with a GDT
- IDT with CPU exception handlers (0-31)
- Remapped PIC and hardware IRQs (32-47)
- Timer tick counter
- Keyboard driver (scancodes to ASCII)
- VGA text output with scrolling and a hardware cursor
- Interactive shell
- `panic`, `ASSERT`, and `print_hex` for debugging
- Physical Memory Manager (bitmap allocator, 4 KB pages, 16 MB)

## Quick start

Install `nasm`, `gcc` (with 32-bit support), `binutils`, `make`, and `qemu`, then:

```bash
make
qemu-system-x86_64 -drive format=raw,file=main.img
```

Clean up with `make clean`.

## Shell commands

```
help     list commands
ticks    show timer ticks
mem      show PMM used/free pages
clear    clear the screen
echo X   print X
reboot   reboot the machine
```

## How it boots

```
BIOS -> bl.asm        loads 32 sectors to 0x8000
     -> stage2.asm    sets up GDT, enters protected mode
     -> kmain()       IDT, keyboard, PMM, interrupts, shell
```

If the kernel outgrows 32 sectors (16 KB), raise the sector count in `bl.asm`.

## Source overview

| File | Role |
|------|------|
| `bl.asm`, `stage2.asm` | Bootloader and protected mode switch |
| `isr.asm`, `idt.c`, `pic.c` | Interrupts and exceptions |
| `timer.c`, `keybord.c` | Timer and keyboard |
| `video.c`, `cmd.c` | Screen output and shell |
| `pmm.c` | Physical memory manager |
| `kernel.c` | Entry point, `panic`, `ASSERT` |
