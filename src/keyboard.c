#include "keyboard.h"
#include "io.h"

#define KEYBOARD_STATUS_PORT 0x64
#define KEYBOARD_DATA_PORT   0x60

// Simple US keyboard layout for lower-case letters, numbers, space, enter, backspace
static const char scancode_ascii[] = {
    0, 0, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
    '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
    0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`', 0, '\\',
    'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0, 0, 0, ' ', 0
};

void keyboard_init(void) {
    // Nothing needed for polling
}

char keyboard_getchar(void) {
    while (1) {
        // Check if output buffer is full (bit 0 of status register)
        if (inb(KEYBOARD_STATUS_PORT) & 0x01) {
            uint8_t scancode = inb(KEYBOARD_DATA_PORT);
            if (scancode & 0x80) {
                // Key release – ignore
                continue;
            }
            if (scancode < sizeof(scancode_ascii)) {
                char c = scancode_ascii[scancode];
                if (c != 0) {
                    return c;
                }
            }
        }
        // Optionally add a tiny delay to avoid hogging CPU
        for (volatile int i = 0; i < 1000; i++);
    }
}
