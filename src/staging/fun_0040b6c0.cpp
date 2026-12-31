#include "hexplore_types.h"

struct Fun0040b6c0Entry {
    s32 id;
    u32 flags;
    u8 unknown_08[0x14 - 0x08];
};

struct Fun0040b6c0Table {
    u8 unknown_00[0x0c];
    s32 count;
    u8 unknown_10[0x14 - 0x10];
    Fun0040b6c0Entry entries[1];

    s32 Count() const { return count; }
};

// @hexplore 0x0040b6c0
// src: EXE 0x0040b6c0
extern "C" s32 FUN_0040b6c0(Fun0040b6c0Table* table, s32 id)
{
    s32 index;

    for (index = 0; index < table->Count(); index++) {
        if (table->entries[index].id == id) {
            table->entries[index].flags |= 0x80000000;
            return 1;
        }
    }
    return 0;
}
