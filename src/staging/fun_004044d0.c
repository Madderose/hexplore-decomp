#include <string.h> /* changes MSVC 4.1 register allocation to match */
#include "hexplore_types.h"

/* One step of a walking path, in map tiles. */
typedef struct Fun004044d0Step {
    u8 x;
    u8 y;
} Fun004044d0Step;

typedef struct Fun004044d0Walk {
    s32 active;
    s32 step_count;
    s32 step_index;
    s32 step_time;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 target_x;
    s32 target_y;
    s32 field_24;
    s32 tile_x;
    s32 tile_y;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 start_time;
    s32 field_40;
    Fun004044d0Step steps[36];
} Fun004044d0Walk;

typedef struct Fun004044d0Map {
    u8 unknown_00[0x18];
    s32 field_18;
    u8 unknown_1c[0x8];
    s32 field_24;
    u8 unknown_28[0x60];
    s32 field_88;
    s32 field_8c;
    u8 unknown_90[0x30];
    s32 field_c0;
} Fun004044d0Map;

typedef struct Fun004044d0Unit {
    u32 flags;
    u8 unknown_004[0x14];
    s32 field_18;
    u8 unknown_01c[0x1c0];
    Fun004044d0Map *map;
    u8 unknown_1e0[0xc];
    s32 field_1ec;
    u8 unknown_1f0[0x4];
    s32 field_1f4;
    s32 field_1f8;
    u8 unknown_1fc[0x4];
    s32 field_200;
    s32 field_204;
    s32 field_208;
    s32 field_20c;
    s32 field_210;
    u8 unknown_214[0x10];
    Fun004044d0Walk walk;
    s32 tile_x;
    s32 tile_y;
} Fun004044d0Unit;

extern u8 FUN_00423990(Fun004044d0Map *map, s32 tile_x, s32 tile_y);
extern s32 FUN_0040f610(s32 cells, s32 width, s32 height, s32 fourth, s32 from_x, s32 from_y, s32 to_x,
                        s32 to_y, s32 tenth, Fun004044d0Step *steps, s32 max_steps);
extern s32 FUN_00416d50(void);
extern s32 FUN_00416d70(void);

// @hexplore 0x004044d0
// src: EXE 0x004044d0
s32 FUN_004044d0(Fun004044d0Map *map, Fun004044d0Unit *unit, s32 x, s32 y)
{
    s32 adjust_target = 0;

    if (unit->flags & 1) {
        Fun004044d0Walk *walk;
        s32 to_x;
        s32 to_y;
        s32 cell;

        if (unit->map == map) {
            if (unit->flags & 0x800) {
                return 0;
            }
            walk = &unit->walk;
            to_y = y >> 4;
            to_x = x >> 4;
            cell = FUN_00423990(unit->map, to_x, to_y);
            if (cell & 0x40) {
                return 0;
            }
            if (cell & 0x19) {
                adjust_target = 1;
            }

            walk->step_count = FUN_0040f610(map->field_24, map->field_88, map->field_8c, map->field_18,
                                            unit->tile_x, unit->tile_y, to_x, to_y, unit->field_18,
                                            walk->steps, 0x20);
            walk->field_10 = unit->field_1f4;
            walk->field_14 = unit->field_1f8;
            unit->field_204 = 0;
            unit->field_208 = 0;
            unit->field_20c = 0;
            unit->field_210 = 0;
            walk->target_x = x;
            walk->target_y = y;
            walk->field_30 = 0;
            walk->field_38 = map->field_c0;
            walk->start_time = FUN_00416d50();
            walk->step_index = 0;

            if (walk->step_count != 0) {
                if (adjust_target == 1) {
                    to_y = walk->steps[walk->step_count - 1].y * 16 + 8;
                    to_x = walk->steps[walk->step_count - 1].x * 16 + 8;
                    walk->target_x = to_x;
                    walk->target_y = to_y;
                }
                walk->active = 1;
                if (!(unit->flags & 2)) {
                    unit->flags |= 0x202;
                    walk->field_18 = unit->field_200;
                    walk->tile_x = unit->tile_x;
                    walk->tile_y = unit->tile_y;
                    walk->step_time = FUN_00416d70();
                    unit->field_204 = 0;
                    unit->field_1ec = 0;
                }
            } else {
                unit->walk.steps[unit->walk.step_index].x = unit->tile_x;
                unit->walk.steps[unit->walk.step_index].y = unit->tile_y;
                unit->walk.steps[unit->walk.step_index + 1].x = unit->tile_x;
                unit->walk.steps[unit->walk.step_index + 1].y = unit->tile_y;
                return 0;
            }
        } else {
            return 0;
        }
    }
    return 1;
}
