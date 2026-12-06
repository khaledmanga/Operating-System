#ifndef INCLUDE_KERNEL_HEAP_H
#define INCLUDE_KERNEL_HEAP_H

#include <stddef.h>
#include <stdint.h>

void heap_init(uintptr_t start, size_t size);
void* kmalloc(size_t size);
void kfree(void* ptr);
void* krealloc(void* ptr, size_t size);
void* kcalloc(size_t count, size_t size);

#endif
