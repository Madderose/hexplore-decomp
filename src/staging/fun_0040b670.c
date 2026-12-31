/* MSVC 4.1 register allocation here depends on the declarations seen first;
   the byte match needs this standard header. */
#include <stdio.h>

#include "hexplore_types.h"

struct Fun0040b670Entry {
    s32 key;
    u8 reserved_04[0x0c];
    u32 value;
};

struct Fun0040b670Table {
    u8 reserved_00[0x0c];
    s32 count;
    u8 reserved_10[0x04];
    struct Fun0040b670Entry entries[1];
};

// @hexplore 0x0040b670
// src: EXE 0x0040b670
s32 FUN_0040b670(struct Fun0040b670Table* table, s32 key, u32 value)
{
    s32 index;

    for (index = 0; index < table->count; index++) {
        if (table->entries[index].key == key) {
            table->entries[index].value = value;
            return 1;
        }
    }
    return 0;
}
