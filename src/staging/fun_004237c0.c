#include "hexplore_types.h"

struct Fun004237c0Cell {
    u8 kind;
    u8 flags;
};

struct Fun004237c0Grid {
    u8 unknown_00[0x28];
    u8* source;
    u8 unknown_2c[0x84 - 0x2c];
    struct Fun004237c0Cell* cells;
    s32 width;
    s32 height;
};

// @hexplore 0x004237c0
// src: EXE 0x004237c0
void FUN_004237c0(struct Fun004237c0Grid* grid)
{
    s32 remaining;
    struct Fun004237c0Cell* cell;
    u8* source;

    cell = grid->cells;
    source = grid->source;
    remaining = grid->height * grid->width;

    while (remaining != 0) {
        u8 value = *source;

        if (value <= 0x7f && value != 0) {
            if (value < 0x3f) {
                cell->flags |= 0x80;
            } else {
                cell->flags |= 0xc0;
            }
        }
        cell->flags |= 0x10;
        remaining--;
        cell++;
        source++;
    }
}
