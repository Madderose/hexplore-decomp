#include <string.h>
#include "hexplore_types.h"

typedef struct Fun00419800Map Fun00419800Map;

typedef struct Fun00419800Entry {
    u32 flags;
    u8 unknown_004[0x0c];
    s32 key;
    u8 unknown_014[0x1c8];
    Fun00419800Map *map;
    u8 unknown_1e0[0x1f0];
} Fun00419800Entry;

HEXPLORE_STATIC_ASSERT(sizeof(Fun00419800Entry) == 0x3d0, fun_00419800_entry_size);

extern Fun00419800Entry DAT_0044e400[4];

extern s32 FUN_0041df00(s32 key, Fun00419800Map *map, s32 x, s32 y, u32 mask);
extern s32 FUN_004044d0(Fun00419800Map *map, Fun00419800Entry *entry, s32 x, s32 y);

// @hexplore 0x00419800
// src: EXE 0x00419800
s32 FUN_00419800(s32 key, Fun00419800Map *map, s32 x, s32 y, Fun00419800Entry *target, u32 mask,
                 s32 grouped)
{
    Fun00419800Entry *entry;
    s32 result = 0;

    if (target == 0) {
        if (grouped) {
            result = FUN_0041df00(key, map, x, y, mask);
            if (!result) {
                grouped = 0;
            }
        }
        if (!grouped) {
            for (entry = DAT_0044e400; entry < DAT_0044e400 + 4; entry++) {
                if ((entry->flags & 1) && entry->key == key && entry->map == map &&
                    (entry->flags & mask) && !(entry->flags & 0x410)) {
                    entry->flags &= ~0x4000;
                    result = FUN_004044d0(map, entry, x, y);
                }
            }
        }
    } else {
        if ((target->flags & 1) && target->key == key && target->map == map &&
            (target->flags & mask) && !(target->flags & 0x410)) {
            target->flags &= ~0x4000;
            result = FUN_004044d0(map, target, x, y);
        }
    }
    return result;
}
