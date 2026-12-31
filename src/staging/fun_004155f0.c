#include "hexplore_types.h"

struct Fun004155f0Entry {
    u32 flags;
    u8 reserved_004[0x17c];
    s32 level_table[10];
    u8 reserved_1a8[0x14];
    s32 value_1bc;
    s32 level;
    s32 next_level;
    s32 limit;
    u8 reserved_1cc[0x204];
};

extern struct Fun004155f0Entry DAT_0044e400[4];
extern s32 DAT_004e5dcc;
extern void FUN_0041c360(struct Fun004155f0Entry* entry);

// @hexplore 0x004155f0
// src: EXE 0x004155f0
void FUN_004155f0(void)
{
    struct Fun004155f0Entry* entry;
    s32 level;
    s32 i;

    level = DAT_004e5dcc;
    if (level < 0) {
        level = 0;
    }
    if (level >= 10) {
        level = 9;
    }

    entry = DAT_0044e400;
    i = 4;
    do {
        if (entry->flags) {
            entry->next_level = level + 1;
            entry->level = level;
            entry->value_1bc = level > 0 ? entry->level_table[level] : 0;
            entry->limit = 0x7fffffff;
            FUN_0041c360(entry);
        }
        entry++;
    } while (--i);
}
