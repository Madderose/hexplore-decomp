#include "hexplore_types.h"
#include <stdlib.h>

typedef struct Fun004046d0Point {
    u8 x;
    u8 y;
} Fun004046d0Point;

typedef struct Fun004046d0Owner {
    u8 unknown_000[0xc0];
    s32 field_c0;
} Fun004046d0Owner;

typedef struct Fun004046d0Object {
    u8 unknown_000[0x1dc];
    Fun004046d0Owner *owner;
    u8 unknown_1e0[0x48];
    s32 path_count;
    s32 path_index;
    u8 unknown_230[0x24];
    s32 step_count;
    u8 unknown_258[0x04];
    s32 field_25c;
    s32 step_time;
    u8 unknown_264[0x04];
    Fun004046d0Point path[0x24];
    s32 tile_x;
    s32 tile_y;
} Fun004046d0Object;

extern s32 FUN_00416d50(void);

// @hexplore 0x004046d0
// src: EXE 0x004046d0
s32 FUN_004046d0(Fun004046d0Object *object, s32 *next_x, s32 *next_y)
{
    s32 from_x;
    s32 from_y;
    s32 to_x;
    s32 to_y;
    s32 step_y = 1;
    s32 step_x = 1;
    s32 now = FUN_00416d50();
    s32 index;
    s32 delta_y;
    s32 delta_x;

    *next_x = object->tile_x;
    *next_y = object->tile_y;
    index = object->path_index;
    to_x = object->path[index + 1].x;
    to_y = object->path[index + 1].y;
    from_x = object->path[index].x;
    from_y = object->path[index].y;

    if (object->tile_x == to_x && object->tile_y == to_y) {
        index++;
        if (object->path_count - 1 <= index) {
            return 0;
        }
        object->path_index = index;
        from_x = object->path[index].x;
        from_y = object->path[index].y;
        to_x = object->path[index + 1].x;
        to_y = object->path[index + 1].y;
        object->step_time = now;
        object->step_count = 1;
        object->field_25c = object->owner->field_c0;
    } else {
        object->step_count++;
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
    delta_x = abs(delta_x);
    delta_y = abs(delta_y);
    if (delta_x >= delta_y) {
        *next_y = (delta_y * object->step_count + delta_x / 2) / delta_x * step_y + from_y;
        *next_x += step_x;
    } else {
        *next_x = (delta_x * object->step_count + delta_y / 2) / delta_y * step_x + from_x;
        *next_y += step_y;
    }
    return 1;
}
