#include <string.h>

#include "hexplore_types.h"

struct Fun00409450Object {
    u8 pad_00[0x94];
    s32 tiles[5];
    s32 tile_count;
    u8 pad_ac[0x24];
    u8* pixels;
};

extern "C" {
extern s32 DAT_004400c4;
extern s32 FUN_00416d50(void);
}

// @hexplore 0x00409450
// src: EXE 0x00409450
extern "C" void FUN_00409450(struct Fun00409450Object* object)
{
    u8 row[128];
    s32 i;
    s32 now;
    u8* tile;

    now = FUN_00416d50();
    if (now < DAT_004400c4) {
        DAT_004400c4 = 0;
    }
    if (DAT_004400c4 + 125 <= now) {
        DAT_004400c4 = now;
        for (i = 0; i < object->tile_count; i++) {
            tile = object->pixels + (object->tiles[i] << 7);
            memcpy(row, tile, 128);
            memcpy(tile, tile + 128, 1920);
            memcpy(tile + 1920, row, 128);
        }
    }
}
