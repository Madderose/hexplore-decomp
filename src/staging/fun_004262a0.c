#include <string.h>

#include "hexplore_types.h"

struct Fun004262a0Item {
    u8 data[20];
};

struct Fun004262a0List {
    u8 reserved_00[0x38];
    struct Fun004262a0Item* items;
    s32 capacity;
};

extern void* FUN_004157d0(u32 size, u32 tag);
extern void FUN_00415900(void* ptr);

// @hexplore 0x004262a0
// src: EXE 0x004262a0
void FUN_004262a0(struct Fun004262a0List* list)
{
    struct Fun004262a0Item* items;

    items = (struct Fun004262a0Item*)FUN_004157d0((list->capacity + 20) * sizeof(struct Fun004262a0Item), 0x8013);
    memset(items, 0xFF, (list->capacity + 20) * sizeof(struct Fun004262a0Item));
    memcpy(items, list->items, list->capacity * sizeof(struct Fun004262a0Item));
    FUN_00415900(list->items);
    list->items = items;
    list->capacity += 20;
}
