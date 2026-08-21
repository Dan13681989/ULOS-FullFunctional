#include "paging.h"
#include "heap.h"
#include "console.h"

#define PAGE_SIZE 4096
#define PAGE_TABLE_SIZE 1024

static uint32_t *page_directory;

void paging_init(void) {
    page_directory = (uint32_t*)kmalloc_a(PAGE_TABLE_SIZE * 4);
    if (!page_directory) {
        console_printf("Failed to allocate page directory\n");
        return;
    }

    uint32_t *first_table = (uint32_t*)kmalloc_a(PAGE_TABLE_SIZE * 4);
    if (!first_table) {
        console_printf("Failed to allocate page table\n");
        return;
    }

    for (int i = 0; i < PAGE_TABLE_SIZE; i++) {
        first_table[i] = (i * PAGE_SIZE) | 0x3;
    }

    for (int i = 0; i < PAGE_TABLE_SIZE; i++) {
        page_directory[i] = 0x2;
    }
    page_directory[0] = (uint32_t)first_table | 0x3;

    __asm__ volatile(
        "mov %0, %%cr3\n"
        "mov %%cr0, %%eax\n"
        "or $0x80000000, %%eax\n"
        "mov %%eax, %%cr0\n"
        :
        : "r"(page_directory)
        : "eax"
    );

    console_printf("Paging enabled (identity map first 4MB)\n");
}
