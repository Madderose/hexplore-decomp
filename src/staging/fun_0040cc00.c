#include "hexplore_types.h"

struct Fun0040cc00Entry {
    s32 active;
    s32 value;
    u8 reserved_008[0x64];
};

struct Fun0040cc00Object {
    u8 reserved_0000[0x2218];
    struct Fun0040cc00Entry entries[300];
};

extern void FUN_0040cc30(s32 value, struct Fun0040cc00Entry* entry);

// @hexplore 0x0040cc00
// src: EXE 0x0040cc00
void FUN_0040cc00(struct Fun0040cc00Object* object)
{
    struct Fun0040cc00Entry* entry = object->entries;
    s32 count = 300;

    do {
        if (entry->active != 0) {
            FUN_0040cc30(entry->value, entry);
        }
        entry++;
    } while (--count);
}
