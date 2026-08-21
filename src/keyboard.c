#include "keyboard.h"
#include "io.h"
#include "console.h"

#define KEYBOARD_PORT 0x60
#define KEYBOARD_BUFFER_SIZE 256

static volatile char buffer[KEYBOARD_BUFFER_SIZE];
static volatile int buf_head = 0;
static volatile int buf_tail = 0;

static const char scancode_ascii[] = {
    0, 0, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
    '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
    0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`', 0, '\\',
    'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0, 0, 0, ' ', 0
};

void keyboard_init(void) {
    buf_head = buf_tail = 0;
}

void keyboard_handler(void) {
    uint8_t scancode = inb(KEYBOARD_PORT);

    if (scancode & 0x80) {
        return;
    }

    if (scancode < sizeof(scancode_ascii)) {
        char c = scancode_ascii[scancode];
        if (c != 0) {
            int next = (buf_tail + 1) % KEYBOARD_BUFFER_SIZE;
            if (next != buf_head) {
                buffer[buf_tail] = c;
                buf_tail = next;
            }
        }
    }
}

int keyboard_haschar(void) {
    return buf_head != buf_tail;
}

char keyboard_getchar(void) {
    while (buf_head == buf_tail) {
        __asm__("hlt");
    }
    char c = buffer[buf_head];
    buf_head = (buf_head + 1) % KEYBOARD_BUFFER_SIZE;
    return c;
}
