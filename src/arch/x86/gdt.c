
#include "arch/x86/gdt.h"
#include "arch/x86/tss.h"

#define GDT_ENTRY_COUNT 6u
#define GDT_SEGMENT_LIMIT 0xFFFFFu
#define GDT_SEGMENT_FLAGS 0xC0u

static gdt_entry_t gdt_entries[GDT_ENTRY_COUNT];
static gdt_pointer_t gdt_pointer;

extern void gdt_load(const gdt_pointer_t *pointer);

static void gdt_set_entry(
    uint32_t index,
    uint32_t base,
    uint32_t limit,
    uint8_t access,
    uint8_t flags
)
{
    gdt_entries[index].limit_low = limit & 0xFFFF;
    gdt_entries[index].base_low = base & 0xFFFF;

    gdt_entries[index].base_middle =
        (base >> 16) & 0xFF;

    gdt_entries[index].access = access;

    gdt_entries[index].granularity =
        ((limit >> 16) & 0x0F) | (flags & 0xF0);

    gdt_entries[index].base_high =
        (base >> 24) & 0xFF;
}

void gdt_init(void)
{
    gdt_set_entry(1, 0, GDT_SEGMENT_LIMIT, 0x9A, GDT_SEGMENT_FLAGS);
    gdt_set_entry(2, 0, GDT_SEGMENT_LIMIT, 0x92, GDT_SEGMENT_FLAGS);
    gdt_set_entry(3, tss_get_address(), sizeof(tss_entry_t) - 1u, 0x89, 0);
    gdt_set_entry(4, 0, GDT_SEGMENT_LIMIT, 0xFA, GDT_SEGMENT_FLAGS);
    gdt_set_entry(5, 0, GDT_SEGMENT_LIMIT, 0xF2, GDT_SEGMENT_FLAGS);

    gdt_pointer.limit = sizeof(gdt_entries) - 1u;
    gdt_pointer.base = (uint32_t)gdt_entries;
    gdt_load(&gdt_pointer);
    tss_load();
}
