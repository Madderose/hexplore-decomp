#include "hexplore_types.h"

struct Fun004042c0Entry {
    u32 flags;
    u8 reserved_04[0x15f];
    u8 field_163;
};

struct Fun004042c0Container {
    u8 reserved_00[0x6c];
    struct Fun004042c0Entry* entries;
};

struct Fun004042c0Arg {
    u8 reserved_00[0x14];
    struct Fun004042c0Container* container;
    u8 reserved_18[0x04];
    s32 index;
    u8 value;
};

// @hexplore 0x004042c0
// src: EXE 0x004042c0
s32 FUN_004042c0(const struct Fun004042c0Arg* arg)
{
    struct Fun004042c0Entry* entry = &arg->container->entries[arg->index];
    if (entry->flags & 0x100) {
        return 0;
    }
    entry->field_163 = arg->value;
    return 1;
}
