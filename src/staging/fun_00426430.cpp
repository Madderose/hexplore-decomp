#include "hexplore_types.h"

/*
 * Register allocation depends on the C++ front end, the inline range test,
 * the reused temporary and the two-part loop initializer.
 */

typedef struct Fun00426430Entry {
    u32 flags;
    u8 unknown_004[0x28];
    u32 state_flags;
    u8 unknown_030[0x10c];
    s32 x;
    s32 y;
    u8 unknown_144[0x20];
} Fun00426430Entry;

typedef struct Fun00426430List {
    u8 unknown_00[0x6c];
    Fun00426430Entry* entries;
    s32 entry_count;
} Fun00426430List;

static __inline s32 Fun00426430InRange(s32 low, s32 high, s32 value)
{
    return low <= value && high >= value;
}

extern "C" {

// @hexplore 0x00426430
// src: EXE 0x00426430
s32 FUN_00426430(Fun00426430List* list, s32 min_x, s32 min_y, s32 max_x, s32 max_y)
{
    s32 index;
    Fun00426430Entry* entry = list->entries;
    s32 value;
    s32 count;

    for (index = 0, count = list->entry_count; index < count; entry++, index++) {
        value = entry->flags;
        if (!(value & 1) || !(value & 4)) {
            continue;
        }
        value = entry->state_flags;
        if (value & 3) {
            continue;
        }
        value = entry->x;
        if (!Fun00426430InRange(min_x, max_x, value)) {
            continue;
        }
        value = entry->y;
        if (Fun00426430InRange(min_y, max_y, value)) {
            return 1;
        }
    }
    return 0;
}

}
