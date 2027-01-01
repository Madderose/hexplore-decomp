#include "hexplore_types.h"

struct Fun00419ce0Action {
    s32 type;
    s32 count;
    s32 extra;
};

struct Fun00419ce0Unit {
    u32 flags;
    u8 unknown_004[0x1dc - 0x004];
    s32 map;
    u8 unknown_1e0[0x240 - 0x1e0];
    s32 fine_x;
    s32 fine_y;
    u8 unknown_248[0x2b0 - 0x248];
    s32 tile_x;
    s32 tile_y;
    u8 unknown_2b8[0x2bc - 0x2b8];
    s32 target_index;
    u8 unknown_2c0[0x2c4 - 0x2c0];
    s32 step_time;
    u8 unknown_2c8[0x3bc - 0x2c8];
    struct Fun00419ce0Action *action;
    u8 unknown_3c0[0x3d0 - 0x3c0];
};

struct Fun00419ce0Item {
    s32 limit;
    u8 unknown_04[0x3c - 0x04];
};

extern struct Fun00419ce0Unit DAT_0044e400[4];
extern struct Fun00419ce0Item DAT_004d7108[];
extern s32 DAT_004e5f58;
extern s32 FUN_004044d0(s32 map, struct Fun00419ce0Unit *unit, s32 x, s32 y);
extern void FUN_0040a650(s32 handle, s32 id);
extern s32 FUN_00416d70(void);
extern void FUN_00418490(struct Fun00419ce0Unit *unit);
extern void FUN_00418910(struct Fun00419ce0Unit *unit);
extern s32 FUN_0041c6c0(struct Fun00419ce0Unit *unit, s32 type, s32 amount, s32 extra);
extern void FUN_0041cb50(struct Fun00419ce0Unit *unit);

// @hexplore 0x00419ce0
// src: EXE 0x00419ce0
void FUN_00419ce0(struct Fun00419ce0Unit *unit)
{
    struct Fun00419ce0Unit *target;
    s32 now;
    s32 x;
    s32 y;
    s32 dx;
    s32 dy;

    if (unit->action == 0) {
        FUN_00418490(unit);
        return;
    }
    target = &DAT_0044e400[unit->target_index];
    now = FUN_00416d70();
    if (target->map == unit->map && (target->flags & 1) && !(target->flags & 0x1000) &&
        unit->action != 0) {
        x = target->tile_x;
        y = target->tile_y;
        dx = unit->tile_x - x;
        if (dx < 0) {
            dx = -dx;
        }
        dy = unit->tile_y - y;
        if (dy < 0) {
            dy = -dy;
        }
        if (dy >= dx) {
            dx = dy;
        }
        if (dx <= 1) {
            if (!(unit->flags & 0x20)) {
                s32 type = unit->action->type;
                s32 amount = DAT_004d7108[type].limit;
                s32 moved;

                if (unit->action->count < amount) {
                    amount = unit->action->count;
                }
                moved = FUN_0041c6c0(target, type, amount, unit->action->extra);
                FUN_0041cb50(target);
                if (moved > 0) {
                    unit->action->count -= moved;
                    FUN_0040a650(DAT_004e5f58, 9);
                } else {
                    FUN_0040a650(DAT_004e5f58, 4);
                }
            }
            FUN_00418490(unit);
            FUN_00418910(unit);
            unit->action = 0;
            return;
        }
        if ((unit->fine_x >> 4) != x || (unit->fine_y >> 4) != y || !(unit->flags & 2)) {
            if (unit->step_time + 1000 < now || !(unit->flags & 2)) {
                if (FUN_004044d0(unit->map, unit, x * 16, y * 16) == 1) {
                    unit->step_time = now;
                    return;
                }
                FUN_00418490(unit);
                FUN_00418910(unit);
                unit->action = 0;
                return;
            }
        }
    } else {
        FUN_00418490(unit);
        FUN_00418910(unit);
        unit->action = 0;
    }
}
