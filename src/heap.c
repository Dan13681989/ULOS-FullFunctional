#include "heap.h"
#include "console.h"

#define HEAP_START 0x200000   // 2 MB, safely after kernel and boot modules
#define HEAP_SIZE  0x100000   // 1 MB heap

#ifdef HEAP_HOST_TEST
static uint8_t heap_area[HEAP_SIZE];
#endif

typedef struct block {
    uint32_t size;
    int free;
    struct block *next;
} block_t;

static block_t *heap_head = 0;

void heap_init(void) {
#ifdef HEAP_HOST_TEST
    heap_head = (block_t *)heap_area;
#else
    heap_head = (block_t *)HEAP_START;
#endif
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

void kfree(void *ptr) {
    if (!ptr) return;
    block_t *block = (block_t*)((uint8_t*)ptr - sizeof(block_t));
    block->free = 1;
}
