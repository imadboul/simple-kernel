#include "video.h"
#include "io.h"

#define VIDEO_MEMORY   0xB8000
#define WHITE_ON_BLACK 0x0F
#define COLS 80
#define ROWS 25

static int cursor = 0;

static void update_cursor(void) {
    outb(0x3D4, 14);
    outb(0x3D5, (cursor >> 8) & 0xFF);
    outb(0x3D4, 15);
    outb(0x3D5, cursor & 0xFF);
}


static void enable_cursor(void) {
    outb(0x3D4, 0x0A);
    outb(0x3D5, (inb(0x3D5) & 0xC0) | 14);  
    outb(0x3D4, 0x0B);
    outb(0x3D5, (inb(0x3D5) & 0xE0) | 15);  
}

static void scroll(void) {
    char *video = (char *)VIDEO_MEMORY;
    /* move rows 1..24 up by one */
    for (int i = 0; i < (ROWS - 1) * COLS * 2; i++)
        video[i] = video[i + COLS * 2];
    /* clear the last row */
    for (int i = (ROWS - 1) * COLS; i < ROWS * COLS; i++) {
        video[i * 2]     = ' ';
        video[i * 2 + 1] = WHITE_ON_BLACK;
    }
    cursor -= COLS;
}

void clear_screen(void) {
    char *video = (char *)VIDEO_MEMORY;
    for (int i = 0; i < ROWS * COLS; i++) {
        video[i * 2]     = ' ';
        video[i * 2 + 1] = WHITE_ON_BLACK;
    }
    cursor = 0;
    enable_cursor();
    update_cursor();
}

void kputchar(char c) {
    char *video = (char *)VIDEO_MEMORY;

    if (c == '\n') {
        cursor = (cursor / COLS + 1) * COLS;
    } else if (c == '\b') {
        if (cursor > 0) {
            cursor--;
            video[cursor * 2]     = ' ';
            video[cursor * 2 + 1] = WHITE_ON_BLACK;
        }
    } else {
        video[cursor * 2]     = c;
        video[cursor * 2 + 1] = WHITE_ON_BLACK;
        cursor++;
    }

    if (cursor >= ROWS * COLS) scroll();
    update_cursor();
}

void print(const char *str) {
    while (*str) kputchar(*str++);
}

void print_hex(unsigned int n) {
    char hex[] = "0123456789ABCDEF";
    kputchar('0');
    kputchar('x');
    for (int i = 28; i >= 0; i -= 4)
        kputchar(hex[(n >> i) & 0xF]);
}