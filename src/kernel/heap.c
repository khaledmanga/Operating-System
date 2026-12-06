#include "kernel/heap.h"

#include <stdbool.h>

#define HEAP_ALIGNMENT ((size_t)sizeof(uintptr_t))
#define HEAP_HEADER_SIZE \
    (((sizeof(heap_block_t) + HEAP_ALIGNMENT - 1u) / HEAP_ALIGNMENT) * \
     HEAP_ALIGNMENT)

typedef struct heap_block {
    size_t size;
    bool is_free;
    struct heap_block* next;
} heap_block_t;

static heap_block_t* heap_head;

static bool align_size(size_t size, size_t* aligned_size)
{
    size_t remainder = size % HEAP_ALIGNMENT;
    size_t padding = remainder == 0 ? 0 : HEAP_ALIGNMENT - remainder;

    if (size > SIZE_MAX - padding)
        return false;

    *aligned_size = size + padding;
    return true;
}

static void split_block(heap_block_t* block, size_t size)
{
    size_t remaining = block->size - size;

    if (remaining < HEAP_HEADER_SIZE + HEAP_ALIGNMENT)
        return;

    heap_block_t* new_block =
        (heap_block_t*)((uintptr_t)block + HEAP_HEADER_SIZE + size);

    new_block->size = remaining - HEAP_HEADER_SIZE;
    new_block->is_free = true;
    new_block->next = block->next;

    block->size = size;
    block->next = new_block;
}

static void heap_coalesce(void)
{
    heap_block_t* block = heap_head;

    while (block != NULL && block->next != NULL)
    {
        heap_block_t* next = block->next;
        uintptr_t block_end =
            (uintptr_t)block + HEAP_HEADER_SIZE + block->size;

        if (block->is_free &&
            next->is_free &&
            block_end == (uintptr_t)next)
        {
            block->size += HEAP_HEADER_SIZE + next->size;
            block->next = next->next;
            continue;
        }

        block = next;
    }
}

static heap_block_t* find_allocated_block(void* ptr)
{
    for (heap_block_t* block = heap_head; block != NULL; block = block->next)
    {
        if (!block->is_free &&
            (uintptr_t)ptr == (uintptr_t)block + HEAP_HEADER_SIZE)
        {
            return block;
        }
    }

    return NULL;
}

static void shrink_block(heap_block_t* block, size_t size)
{
    if (size >= block->size)
        return;

    size_t previous_size = block->size;
    split_block(block, size);
    if (block->size == previous_size)
        return;

    heap_coalesce();
}

static bool expand_block(heap_block_t* block, size_t size)
{
    size_t combined_size = block->size;
    heap_block_t* next = block->next;

    while (next != NULL && next->is_free)
    {
        uintptr_t block_end =
            (uintptr_t)block + HEAP_HEADER_SIZE + combined_size;

        if (block_end != (uintptr_t)next ||
            combined_size > SIZE_MAX - HEAP_HEADER_SIZE - next->size)
        {
            break;
        }

        combined_size += HEAP_HEADER_SIZE + next->size;
        if (combined_size >= size)
        {
            block->size = combined_size;
            block->next = next->next;
            split_block(block, size);
            return true;
        }

        next = next->next;
    }

    return false;
}

static void* heap_memcpy(void* dest, const void* src, size_t size)
{
    unsigned char* d = (unsigned char*)dest;
    const unsigned char* s = (const unsigned char*)src;

    for (size_t i = 0; i < size; i++)
        d[i] = s[i];

    return dest;
}

void heap_init(uintptr_t start, size_t size)
{
    heap_head = NULL;

    uintptr_t remainder = start % HEAP_ALIGNMENT;
    uintptr_t offset = remainder == 0 ? 0 : HEAP_ALIGNMENT - remainder;

    if (start > UINTPTR_MAX - offset || offset >= size)
        return;

    uintptr_t aligned_start = start + offset;
    size -= (size_t)offset;

    if (size > UINTPTR_MAX - aligned_start)
        return;

    size -= size % HEAP_ALIGNMENT;
    if (size <= HEAP_HEADER_SIZE)
        return;

    heap_head = (heap_block_t*)aligned_start;
    heap_head->size = size - HEAP_HEADER_SIZE;
    heap_head->is_free = true;
    heap_head->next = NULL;
}

void* kmalloc(size_t size)
{
    if (size == 0 || !align_size(size, &size))
        return NULL;

    for (heap_block_t* block = heap_head; block != NULL; block = block->next)
    {
        if (block->is_free && block->size >= size)
        {
            split_block(block, size);
            block->is_free = false;
            return (void*)((uintptr_t)block + HEAP_HEADER_SIZE);
        }
    }

    return NULL;
}

void kfree(void* ptr)
{
    if (ptr == NULL)
        return;

    heap_block_t* block = find_allocated_block(ptr);
    if (block == NULL)
        return;

    block->is_free = true;
    heap_coalesce();
}

void* kcalloc(size_t count, size_t size)
{
    if (count == 0 || size == 0 || count > SIZE_MAX / size)
        return NULL;

    size_t total = count * size;
    unsigned char* ptr = (unsigned char*)kmalloc(total);

    if (ptr == NULL)
        return NULL;

    for (size_t i = 0; i < total; i++)
        ptr[i] = 0;

    return ptr;
}

void* krealloc(void* ptr, size_t size)
{
    if (ptr == NULL)
        return kmalloc(size);

    if (size == 0)
    {
        kfree(ptr);
        return NULL;
    }

    size_t aligned_size;
    if (!align_size(size, &aligned_size))
        return NULL;

    heap_block_t* block = find_allocated_block(ptr);
    if (block == NULL)
        return NULL;

    if (block->size >= aligned_size)
    {
        shrink_block(block, aligned_size);
        return ptr;
    }

    if (expand_block(block, aligned_size))
        return ptr;

    void* new_ptr = kmalloc(aligned_size);
    if (new_ptr == NULL)
        return NULL;

    heap_memcpy(new_ptr, ptr, block->size);
    kfree(ptr);

    return new_ptr;
}
