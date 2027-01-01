#include <stdlib.h>
#include "hexplore_types.h"

typedef struct Fun004049f0Node {
    u8 x;
    u8 y;
} Fun004049f0Node;

typedef struct Fun004049f0Map Fun004049f0Map;

typedef struct Fun004049f0Mover {
    u8 unknown_000[0x1dc];
    Fun004049f0Map *map;
    u8 unknown_1e0[0x48];
    s32 path_length;
    s32 path_index;
    u8 unknown_230[0x24];
    s32 progress;
    u8 unknown_258[0x10];
    Fun004049f0Node path[36];
    s32 x;
    s32 y;
} Fun004049f0Mover;

extern u8 FUN_00423990(Fun004049f0Map *map, s32 x, s32 y);

// @hexplore 0x004049f0
// src: EXE 0x004049f0
s32 FUN_004049f0(Fun004049f0Mover *mover, s32 *out_x, s32 *out_y)
{
    s32 sign_x;
    s32 sign_y;
    s32 prev_x;
    s32 prev_y;
    s32 next_x;
    s32 next_y;
    s32 count;
    s32 step;
    s32 dx;
    s32 dy;
    s32 abs_dy;
    s32 abs_dx;
    s32 tile;

    sign_x = sign_y = 1;
    *out_x = mover->x;
    *out_y = mover->y;
    next_x = mover->path[mover->path_index + 1].x;
    next_y = mover->path[mover->path_index + 1].y;
    prev_x = mover->path[mover->path_index].x;
    prev_y = mover->path[mover->path_index].y;
    step = mover->progress;
    count = 0;

    for (;;) {
        if (mover->x == next_x && mover->y == next_y) {
            if (mover->path_length - 1 <= mover->path_index + 1) {
                return 0;
            }
            prev_x = mover->path[mover->path_index + 1].x;
            next_x = mover->path[mover->path_index + 2].x;
            step = 1;
            prev_y = mover->path[mover->path_index + 1].y;
            next_y = mover->path[mover->path_index + 2].y;
        } else {
            step++;
        }
        dx = next_x - prev_x;
        dy = next_y - prev_y;
        if (next_x < prev_x) {
            sign_x = -1;
        }
        if (dy < 0) {
            sign_y = -1;
        }
        abs_dx = abs(dx);
        abs_dy = abs(dy);
        if (abs_dy <= abs_dx) {
            *out_y = (step * abs_dy + abs_dx / 2) / abs_dx * sign_y + prev_y;
            *out_x += sign_x;
        } else {
            *out_x = (step * abs_dx + abs_dy / 2) / abs_dy * sign_x + prev_x;
            *out_y += sign_y;
        }
        if (count == 0) {
            tile = FUN_00423990(mover->map, *out_x, *out_y);
            if (!(tile & 0x40)) {
                return 0;
            }
            count = 1;
        } else {
            tile = FUN_00423990(mover->map, *out_x, *out_y);
            if (!(tile & 0x40)) {
                return count;
            }
            count++;
        }
    }
}
