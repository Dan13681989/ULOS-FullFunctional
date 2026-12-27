#include <stdio.h>
#include <assert.h>
#include "heap.h"

int main(void) {
    heap_init();

    void *a = kmalloc(64);
    assert(a != NULL);

    void *b = kmalloc(128);
    assert(b != NULL);
    assert(b != a);

    kfree(a);

    void *c = kmalloc(64);
    assert(c != NULL);

    printf("test_heap: PASS\n");
    return 0;
}
