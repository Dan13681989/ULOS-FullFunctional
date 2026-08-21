#include "heap.h"
#include "console.h"

#define HEAP_START 0x100000
#define HEAP_SIZE  0x100000

typedef struct block {
    uint32_t size;
    int free;
    struct block *next;
} block_t;

static block_t *heap_head = (block_t*)HEAP_START;

void heap_init(void) {
    heap_head->size = HEAP_SIZE - sizeof(block_t);
    heap_head->free = 1;
    heap_head->next = 0;
}

void *kmalloc(uint32_t size) {
    block_t *curr = heap_head;
    while (curr) {
        if (curr->free && curr->size >= size) {
            if (curr->size > size + sizeof(block_t) + 4) {
                block_t *new_block = (block_t*)((uint8_t*)curr + sizeof(block_t) + size);
                new_block->size = curr->size - sizeof(block_t) - size;
                new_block->free = 1;
                new_block->next = curr->next;
                curr->next = new_block;
                curr->size = size;
            }
            curr->free = 0;
            return (void*)((uint8_t*)curr + sizeof(block_t));
        }
        curr = curr->next;
    }
    return 0;
}

void *kmalloc_a(uint32_t size) {
    void *ptr = kmalloc(size + 4095);
    if (!ptr) return 0;
    uint32_t addr = (uint32_t)ptr;
    if (addr & 0xFFF) {
        addr = (addr + 0x1000) & ~0xFFF;
    }
    return (void*)addr;
}

void kfree(void *ptr) {
    if (!ptr) return;
    block_t *block = (block_t*)((uint8_t*)ptr - sizeof(block_t));
    block->free = 1;
}
