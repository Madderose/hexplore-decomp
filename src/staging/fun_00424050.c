#include "hexplore_types.h"

extern s32 DAT_004d60b0[0x400];

extern s32 FUN_004217a0(const u8 *tile_set, s32 tile_index, u16 *surface, s32 x, s32 y);

// @hexplore 0x00424050
// src: EXE 0x00424050
void FUN_00424050(u16 *surface, const u8 *tile_set, u32 tile, s32 x, s32 y, s32 skip)
{
    u16 *dest;
    s32 row;
    s32 column;
    s32 *cached;

    if (skip != 0) {
        return;
    }
    x &= 0x1f0;
    y &= 0x1f0;
    dest = surface + (y << 9) + x;
    if (tile == 0xfff) {
        for (row = 0; row < 16; row++) {
            for (column = 0; column < 16; column++) {
                dest[column] = 0x4801;
            }
            dest += 0x200;
        }
        DAT_004d60b0[(x >> 4) + y * 2] = tile;
    } else {
        cached = &DAT_004d60b0[(x >> 4) + y * 2];
        if (*cached != tile) {
            *cached = tile;
            if (tile & 0x8000) {
                tile = (tile & 0x4000) >> 14;
            }
            tile &= 0xfff;
            FUN_004217a0(tile_set, tile, surface, x, y);
        }
    }
}
