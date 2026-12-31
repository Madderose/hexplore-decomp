#include "hexplore_types.h"

struct Fun0040b710Entry {
    s32 id;
    u32 flags;
    u8 unknown_08[0x0c];
};

struct Fun0040b710Table {
    u8 unknown_00[0x0c];
    s32 count;
    u8 unknown_10[0x04];
    struct Fun0040b710Entry entries[1];
};

extern "C" {

// @hexplore 0x0040b710
// src: EXE 0x0040b710
s32 FUN_0040b710(struct Fun0040b710Table* table, s32 id)
{
    s32* entry_count = &table->count;
    s32 index;
    struct Fun0040b710Entry* entry;

    for (index = 0; index < *entry_count; index++) {
        entry = &table->entries[index];
        if (entry->id == id) {
            table->entries[index].flags &= 0x7fffffff;
            return 1;
        }
    }
    return 0;
}

}
