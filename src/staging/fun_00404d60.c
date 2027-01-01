#include <stdlib.h>
#include "hexplore_types.h"

typedef struct Fun00404d60Point {
    u8 x;
    u8 y;
} Fun00404d60Point;

typedef struct Fun00404d60Info {
    u8 reserved_00[0xc0];
    s32 unknown_c0;
} Fun00404d60Info;

typedef struct Fun00404d60Mover {
    u8 reserved_000[0x74];
    Fun00404d60Info *info;
    u8 reserved_078[0x40];
    s32 point_count;
    s32 point_index;
    u8 reserved_0c0[0x24];
    s32 tick;
    s32 unknown_e8;
    s32 unknown_ec;
    u8 reserved_0f0[0x08];
    Fun00404d60Point points[0x22];
    s32 x;
    s32 y;
} Fun00404d60Mover;

HEXPLORE_STATIC_ASSERT(sizeof(Fun00404d60Mover) == 0x144, fun_00404d60_mover_size);

// @hexplore 0x00404d60
// src: EXE 0x00404d60
s32 FUN_00404d60(Fun00404d60Mover *mover, s32 *out_x, s32 *out_y)
{
    s32 step_y = 1;
    s32 step_x = 1;
    s32 index;
    s32 from_x;
    s32 from_y;
    s32 to_x;
    s32 to_y;
    s32 delta_x;
    s32 delta_y;
    s32 abs_y;
    s32 abs_x;

    *out_x = mover->x;
    *out_y = mover->y;

    index = mover->point_index;
    to_x = mover->points[index + 1].x;
    to_y = mover->points[index + 1].y;
    from_x = mover->points[index].x;
    from_y = mover->points[index].y;

    if (mover->x == to_x && mover->y == to_y) {
        index++;
        if (mover->point_count - 1 <= index) {
            return 0;
        }
        mover->point_index = index;
        from_x = mover->points[index].x;
        from_y = mover->points[index].y;
        to_x = mover->points[index + 1].x;
        to_y = mover->points[index + 1].y;
        mover->tick = 1;
        mover->unknown_ec = mover->info->unknown_c0;
    } else {
        mover->tick++;
    }

    if (to_x == from_x && to_y == from_y) {
        return 0;
    }
    delta_x = to_x - from_x;
    delta_y = to_y - from_y;
    if (to_x < from_x) {
        step_x = -1;
    }
    if (delta_y < 0) {
        step_y = -1;
    }
    abs_x = abs(delta_x);
    abs_y = abs(delta_y);
    if (abs_x >= abs_y) {
        *out_y = (abs_y * mover->tick + abs_x / 2) / abs_x * step_y + from_y;
        *out_x += step_x;
    } else {
        *out_x = (abs_x * mover->tick + abs_y / 2) / abs_y * step_x + from_x;
        *out_y += step_y;
    }
    return 1;
}
