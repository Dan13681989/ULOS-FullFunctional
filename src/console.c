#include "console.h"
#include <stdarg.h>

#define VGA_WIDTH  80
#define VGA_HEIGHT 25
#define VGA_MEMORY 0xB8000
#define SERIAL_PORT 0x3F8

static inline void outb(unsigned short port, unsigned char val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port) : "memory");
}

static inline unsigned char inb(unsigned short port) {
    unsigned char ret;
    __asm__ volatile ("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

static void serial_init(void) {
    outb(SERIAL_PORT + 1, 0x00);  /* disable interrupts */
    outb(SERIAL_PORT + 3, 0x80);  /* enable DLAB */
    outb(SERIAL_PORT + 0, 0x03);  /* divisor 3 = 38400 baud */
    outb(SERIAL_PORT + 1, 0x00);
    outb(SERIAL_PORT + 3, 0x03);  /* 8N1 */
    outb(SERIAL_PORT + 2, 0xC7);  /* enable FIFO */
    outb(SERIAL_PORT + 4, 0x0B);  /* RTS/DSR, IRQs on */
}

static void serial_putc(char c) {
    while ((inb(SERIAL_PORT + 5) & 0x20) == 0) { }  /* wait THRE */
    outb(SERIAL_PORT, (unsigned char)c);
}
static unsigned short *vga_buffer = (unsigned short *)VGA_MEMORY;
static int cursor_x = 0, cursor_y = 0;

static void console_scroll(void) {
    for (int y = 1; y < VGA_HEIGHT; y++) {
        for (int x = 0; x < VGA_WIDTH; x++) {
            vga_buffer[(y-1) * VGA_WIDTH + x] = vga_buffer[y * VGA_WIDTH + x];
        }
    }
    for (int x = 0; x < VGA_WIDTH; x++) {
        vga_buffer[(VGA_HEIGHT-1) * VGA_WIDTH + x] = (unsigned short)' ' | (0x07 << 8);
    }
    cursor_y = VGA_HEIGHT - 1;
    cursor_x = 0;
}

void console_putchar(char c) {
    serial_putc(c);
    if (c == '\b') {
        if (cursor_x > 0)
            cursor_x--;
        return;
    }
    if (c == '\n') {
        cursor_x = 0;
        cursor_y++;
        if (cursor_y >= VGA_HEIGHT)
            console_scroll();
        return;
    }
    if (c == '\r') {
        cursor_x = 0;
        return;
    }

    vga_buffer[cursor_y * VGA_WIDTH + cursor_x] = (unsigned short)c | (0x07 << 8);
    cursor_x++;
    if (cursor_x >= VGA_WIDTH) {
        cursor_x = 0;
        cursor_y++;
        if (cursor_y >= VGA_HEIGHT)
            console_scroll();
    }
}

void console_init(void) {
    serial_init();
    cursor_x = 0;
    cursor_y = 0;
    for (int y = 0; y < VGA_HEIGHT; y++) {
        for (int x = 0; x < VGA_WIDTH; x++) {
            vga_buffer[y * VGA_WIDTH + x] = (unsigned short)' ' | (0x07 << 8);
        }
    }
}

static void console_print_int(int n) {
    if (n == 0) {
        console_putchar('0');
        return;
    }
    if (n < 0) {
        console_putchar('-');
        n = -n;
    }
    char buf[16];
    int i = 0;
    while (n > 0) {
        buf[i++] = '0' + (n % 10);
        n /= 10;
    }
    while (i > 0) {
        console_putchar(buf[--i]);
    }
}

void console_printf(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);

    for (const char *p = fmt; *p; p++) {
        if (*p != '%') {
            console_putchar(*p);
            continue;
        }
        p++;
        if (*p == '\0') break;
        switch (*p) {
            case 'd':
                console_print_int(va_arg(ap, int));
                break;
            case 'c':
                console_putchar((char)va_arg(ap, int));
                break;
            case 's': {
                char *s = va_arg(ap, char*);
                while (*s) console_putchar(*s++);
                break;
            }
            default:
                console_putchar('%');
                console_putchar(*p);
        }
    }
    va_end(ap);
}
