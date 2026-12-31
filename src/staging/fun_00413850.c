#include "hexplore_types.h"

struct Fun00413850Entry {
    u32 flags;
    u8 reserved_04[0x08];
};

struct Fun00413850Table {
    u8 reserved_00[0xf0];
    struct Fun00413850Entry* entries;
};

struct Fun00413850State {
    u8 reserved_00[0x14];
    struct Fun00413850Table* table;
    u8 reserved_18[0x04];
    s32 entry_index;
    u32 low_bits;
};

// @hexplore 0x00413850
// src: EXE 0x00413850
void FUN_00413850(const struct Fun00413850State* state)
{
    struct Fun00413850Entry* entry = &state->table->entries[state->entry_index];
    entry->flags &= ~7;
    entry->flags |= state->low_bits & 7;
}
