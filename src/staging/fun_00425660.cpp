#include <stdlib.h>
#include "hexplore_types.h"

struct Fun00425660Map {
    u8 field_00[0x84];
    u16* cells;
    s32 width;
    s32 height;
};

extern "C" {

extern u16 DAT_00449118[];

// @hexplore 0x00425660
// src: EXE 0x00425660
void FUN_00425660(Fun00425660Map* map, s32 center_x, s32 center_y, s32 radius)
{
    s32 dx;
    s32 dy;

    for (dy = -radius; radius >= dy; dy++) {
        for (dx = -radius; radius >= dx; dx++) {
            if ((DAT_00449118[abs(dy) * 64 + abs(dx)] >> 8) <= radius &&
                center_x + dx >= 0 && center_x + dx < map->width &&
                center_y + dy >= 0 && center_y + dy < map->height) {
                map->cells[(center_y + dy) * map->width + center_x + dx] &= 0xefff;
            }
        }
    }
}

}
