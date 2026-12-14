#include "cmd.h"
#include "video.h"
#include "timer.h"
#include "pmm.h"
#include "io.h"



static int str_eq(const char *a, const char *b) {
    while (*a && *b) {
        if (*a != *b) return 0;
        a++; b++;
    }
    return *a == *b;
}

static int str_starts(const char *s, const char *prefix) {
    while (*prefix) {
        if (*s != *prefix) return 0;
        s++; prefix++;
    }
    return 1;
}

static void print_uint(unsigned int n) {
    char buf[16];
    int i = 0;
    if (n == 0) { kputchar('0'); return; }
    while (n > 0) {
        buf[i++] = '0' + (n % 10);
        n /= 10;
    }
    while (i > 0) kputchar(buf[--i]);
}



static void reboot(void) {
    /* wait for the keyboard controller */
    while (inb(0x64) & 0x02) { }
    outb(0x64, 0xFE);          /* pulse the reset line */
    /* if that didn't work */
    asm volatile("cli");
    asm volatile("lidt (0)");
    asm volatile("int $0x03");
    while (1) { }
}

/* ---- the commands ---- */

static void cmd_help(void) {
    print("Commands:\n");
    print("  help    - list commands\n");
    print("  ticks   - show timer ticks\n");
    print("  mem     - show PMM stats\n");
    print("  clear   - clear screen\n");
    print("  echo X  - print X\n");
    print("  reboot  - reboot the machine\n");
}

static void cmd_ticks(void) {
    print("ticks: ");
    print_uint(get_ticks());
    print("\n");
}

static void cmd_mem(void) {
    unsigned int used, free;
    pmm_stats(&used, &free);
    print("PMM: ");
    print_uint(used);
    print(" used, ");
    print_uint(free);
    print(" free (pages of 4 KB)\n");
}

static void cmd_echo(const char *arg) {
    print(arg);
    print("\n");
}

void handle_command(char *line) {
    /* skip leading spaces */
    while (*line == ' ') line++;

    if (str_eq(line, "help")) {
        cmd_help();
    } else if (str_eq(line, "ticks")) {
        cmd_ticks();
    } else if (str_eq(line, "mem")) {
        cmd_mem();
    } else if (str_eq(line, "clear")) {
        clear_screen();
    } else if (str_eq(line, "reboot")) {
        reboot();
    } else if (str_starts(line, "echo ")) {
        cmd_echo(line + 5);
    } else if (str_eq(line, "")) {
       
    } else {
        print("unknown command: ");
        print(line);
        print("\n");
    }

    print("MyOS> ");
}