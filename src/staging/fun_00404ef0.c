#include <stdlib.h>
#include "hexplore_types.h"

struct Fun00404ef0Point {
    u8 x;
    u8 y;
};

struct Fun00404ef0Actor {
    u8 reserved_000[0xb8];
    s32 point_count;
    s32 point_index;
    u8 reserved_0c0[0x24];
    s32 speed;
    u8 reserved_0e8[0x10];
    struct Fun00404ef0Point points[34];
    s32 x;
    s32 y;
};

// @hexplore 0x00404ef0
// src: EXE 0x00404ef0
s32 FUN_00404ef0(struct Fun00404ef0Actor* actor, s32* out_x, s32* out_y)
{
    s32 step_y = 1;
    s32 step_x = 1;
    s32 from_x;
    s32 from_y;
    s32 to_x;
    s32 to_y;
    s32 dy;
    s32 dx;
    s32 distance;

    *out_x = actor->x;
    *out_y = actor->y;
    to_x = actor->points[actor->point_index + 1].x;
    to_y = actor->points[actor->point_index + 1].y;
    from_x = actor->points[actor->point_index].x;
    from_y = actor->points[actor->point_index].y;
    distance = actor->speed;

    if (actor->x == to_x && actor->y == to_y) {
        if (actor->point_count - 1 <= actor->point_index + 1) {
            return 0;
        }
        from_x = to_x;
        from_y = to_y;
        to_x = actor->points[actor->point_index + 2].x;
        to_y = actor->points[actor->point_index + 2].y;
        distance = 1;
    } else {
        distance++;
    }

    if (to_x == from_x && to_y == from_y) {
        return 0;
    }

    dx = to_x - from_x;
    dy = to_y - from_y;
    if (to_x < from_x) {
        step_x = -1;
    }
    if (dy < 0) {
        step_y = -1;
    }
    dx = abs(dx);
    dy = abs(dy);

    if (dx >= dy) {
        *out_y = (distance * dy + dx / 2) / dx * step_y + from_y;
        *out_x += step_x;
    } else {
        *out_x = (distance * dx + dy / 2) / dy * step_x + from_x;
        *out_y += step_y;
    }
    return 1;
}
