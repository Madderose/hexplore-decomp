#include <string.h>
#include <stdlib.h>
#include "hexplore_types.h"

typedef struct Fun0041df00Map {
    u8 unknown_000[0x14];
    s32 field_14;
    u8 unknown_018[0x70];
    s32 width;
    s32 height;
} Fun0041df00Map;

typedef struct Fun0041df00Entry {
    u32 flags;
    u8 unknown_004[0xc];
    s32 field_10;
    u8 unknown_014[4];
    u32 move_flags;
    u8 unknown_01c[0x1c0];
    s32 selected;
    u8 unknown_1e0[0xd0];
    s32 x;
    s32 y;
    u8 unknown_2b8[0x118];
} Fun0041df00Entry;

extern Fun0041df00Entry DAT_0044e400[4];
extern s32 DAT_004e5fe4;
extern s32 FUN_00419900(Fun0041df00Map* map, u32 flags, s32 key);
extern s32 FUN_004044d0(Fun0041df00Map* map, Fun0041df00Entry* entry, s32 x, s32 y);
extern s32 FUN_00405800(Fun0041df00Map* map, u32 flags, s32 x, s32 y, s32 to_x, s32 to_y,
                        s32 a, s32 b, s32 max_x, s32 max_y, s32* out_x, s32* out_y);
extern void FUN_00410f70(Fun0041df00Map* map, s32 kind, s32 x, s32 y, s32 value);

static __inline s32 find_step(Fun0041df00Map* map, u32 flags, s32 x, s32 y, s32 to_x,
                              s32 to_y, s32* out_x, s32* out_y)
{
    return FUN_00405800(map, flags, x, y, to_x, to_y, 0, 0, map->width - 1, map->height - 1,
                        out_x, out_y);
}

// @hexplore 0x0041df00
// src: EXE 0x0041df00
s32 FUN_0041df00(s32 key, Fun0041df00Map* map, s32 x, s32 y, u32 mask)
{
    s32 index;
    s32 i;
    s32 result;
    s32 tile_x;
    s32 tile_y;
    s32 out_x;
    s32 out_y;
    s32 dist;
    s32 dx;
    s32 dy;
    Fun0041df00Entry* entry;

    index = FUN_00419900(map, 8, key);
    if (index == -1) {
        return 0;
    }
    if (DAT_0044e400[index].flags & 0x10) {
        return 0;
    }
    tile_x = x >> 4;
    tile_y = y >> 4;
    result = FUN_004044d0(map, &DAT_0044e400[index], x, y);
    DAT_0044e400[index].flags &= ~0x4000;
    if (result != 0) {
        for (i = 0; i < 4; i++) {
            entry = &DAT_0044e400[i];
            if (i != index && (entry->flags & 1) && entry->field_10 == key &&
                entry->selected == (s32)map && (entry->flags & mask) &&
                !(entry->flags & 0x410)) {
                dx = entry->x - DAT_0044e400[index].x;
                dy = entry->y - DAT_0044e400[index].y;
                dist = abs(dx);
                if (dist < abs(dy)) {
                    dist = abs(dy);
                }
                if (dist > 7) {
                    FUN_004044d0(map, entry, x, y);
                } else if (!find_step(map, (entry->move_flags & ~0x80) | 0x40, tile_x, tile_y,
                                      tile_x + dx, tile_y + dy, &out_x, &out_y)) {
                    FUN_004044d0(map, entry, x, y);
                } else {
                    if (entry->field_10 == DAT_004e5fe4) {
                        FUN_00410f70(map, 7, out_x * 16 + 8, out_y * 16 + 8, map->field_14);
                    }
                    FUN_004044d0(map, entry, out_x * 16, out_y * 16);
                }
                entry->flags &= ~0x4000;
            }
        }
    }
    return result;
}
