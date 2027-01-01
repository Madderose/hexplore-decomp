#include "hexplore_types.h"

struct Fun00423ad0Map {
    u8 reserved_00[0x88];
    s32 width;
    s32 height;
};

extern "C" {
extern s32 DAT_004d5ff0[24];
extern s32 DAT_004d6050[24];
extern void FUN_00409990(struct Fun00423ad0Map *map, s32 x, s32 y, s32 *first, s32 *second);
extern u8 FUN_00423990(struct Fun00423ad0Map *map, s32 x, s32 y);
}

// @hexplore 0x00423ad0
// src: EXE 0x00423ad0
extern "C" s32 FUN_00423ad0(struct Fun00423ad0Map *map, s32 *position_x, s32 *position_y, u8 mask)
{
    s32 found;
    s32 origin_x;
    s32 origin_y;
    s32 x;
    s32 y;
    s32 blocked;
    s32 extra;
    s32 i;

    found = 0;
    origin_x = *position_x >> 4;
    origin_y = *position_y >> 4;
    for (i = 0; i < 24; i++) {
        x = DAT_004d5ff0[i] + origin_x;
        y = DAT_004d6050[i] + origin_y;
        if (x >= 0 && y >= 0 && map->width > x && map->height > y) {
            FUN_00409990(map, x, y, &blocked, &extra);
            if (!(mask & FUN_00423990(map, x, y)) && blocked != 1) {
                found = 1;
                x = (x << 4) + 8;
                y = (y << 4) + 8;
                break;
            }
        }
    }
    if (found == 1) {
        *position_x = x;
        *position_y = y;
    }
    return found;
}
