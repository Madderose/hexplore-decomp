/* <string.h> is unused; it is kept for the MSVC 4.1 symbol-table context. */
#include <string.h>
#include "hexplore_types.h"

struct Fun00419ee0Base {
    u32 flags;
    u8 reserved_04[0x5c];
};

struct Fun00419ee0Item {
    u8 reserved_00[0x0c];
    u32 flags_0c;
    u8 reserved_10[0x0c];
    s32 field_1c;
    u8 reserved_20[0x14];
    s32 cooldown;
    u8 reserved_38[0x04];
};

struct Fun00419ee0Action {
    u32 flags;
    s32 type;
    s32 last_time;
};

struct Fun00419ee0Unit {
    u32 flags;
    u8 reserved_004[0x04];
    u32 field_08;
    u8 reserved_00c[0x1b4];
    s32 field_1c0;
    u8 reserved_1c4[0x18];
    s32 map;
    u8 reserved_1e0[0x14];
    s32 field_1f4;
    s32 field_1f8;
    u8 reserved_1fc[0xb4];
    s32 tile_x;
    s32 tile_y;
    u8 reserved_2b8[0x04];
    s32 target_x;
    s32 target_y;
    u8 reserved_2c4[0x04];
    s32 field_2c8;
    u8 reserved_2cc[0x8c];
    struct Fun00419ee0Action *action;
    u8 reserved_35c[0x60];
    s32 field_3bc;
};

extern struct Fun00419ee0Base DAT_004401a8[];
extern struct Fun00419ee0Item DAT_004d70e8[];

extern s32 FUN_00405380(s32 *sx, s32 *sy, s32 tx, s32 ty);
extern void FUN_0040e090(s32 map, s32 field_1c, s32 field_1c0, u32 proj_flags,
                         s32 sx, s32 sy, s32 tx, s32 ty, s32 angle,
                         s32 *p_tile_x, s32 *p_tile_y, s32 *p_1f4, s32 *p_1f8);
extern s32 FUN_00415c20(s32 dx, s32 dy, s32 scale);
extern s32 FUN_00416d70(void);
extern void FUN_00418490(struct Fun00419ee0Unit *unit);
extern void FUN_00418530(struct Fun00419ee0Unit *unit, s32 angle, s32 arg2);
extern void FUN_00418910(struct Fun00419ee0Unit *unit);
extern u8 FUN_00423990(s32 map, s32 x, s32 y);
extern s32 FUN_00425b60(struct Fun00419ee0Unit *unit, struct Fun00419ee0Action *action);

// @hexplore 0x00419ee0
// src: EXE 0x00419ee0
void FUN_00419ee0(struct Fun00419ee0Unit *unit)
{
    s32 now;
    struct Fun00419ee0Action *action;
    struct Fun00419ee0Item *item;
    struct Fun00419ee0Base *base;
    s32 target_x;
    s32 target_y;
    s32 cooldown;

    now = FUN_00416d70();
    action = unit->action;
    if (action == 0) {
        FUN_00418490(unit);
        return;
    }
    item = &DAT_004d70e8[action->type];
    base = &DAT_004401a8[item->field_1c];
    target_x = unit->target_x;
    target_y = unit->target_y;
    if (target_x == unit->tile_x && unit->tile_y == target_y) {
        FUN_00418490(unit);
        return;
    }
    if (unit->flags & 2) {
        FUN_00418910(unit);
        return;
    }
    if (unit->flags & 0x20000) {
        cooldown = item->cooldown >> 1;
        if (cooldown <= 0) {
            cooldown = 1;
        }
    } else {
        cooldown = item->cooldown;
    }
    if (action->last_time + cooldown * 100 <= now) {
        s32 angle = FUN_00415c20((target_x - unit->tile_x) << 4, (target_y - unit->tile_y) << 4, 0x800);
        s32 sx = unit->tile_x;
        s32 sy = unit->tile_y;
        s32 *p_1f4 = 0;
        s32 *p_1f8 = 0;
        s32 *p_tile_x = 0;
        s32 *p_tile_y = 0;
        u32 proj_flags = unit->field_08 | 0x80000000;
        s32 do_fire;

        if (unit->flags & 0x40000) {
            proj_flags |= 0x4000000;
        }
        FUN_00418530(unit, angle, -1);
        if (base->flags & 0x10) {
            p_1f4 = &unit->field_1f4;
            p_1f8 = &unit->field_1f8;
            p_tile_x = &unit->tile_x;
            p_tile_y = &unit->tile_y;
            angle = 0;
            if (base->flags & 0x20000) {
                unit->flags |= 0x8000;
            }
            if (base->flags & 0x40000) {
                unit->flags |= 0x10000;
            }
        }
        do_fire = 1;
        if (item->flags_0c & 0x400) {
            u32 tile_flags;
            proj_flags |= 0x8000000;
            FUN_00405380(&sx, &sy, target_x, target_y);
            tile_flags = FUN_00423990(unit->map, sx, sy);
            if (tile_flags & 0x0b) {
                do_fire = 0;
            }
            sx = unit->tile_x;
            sy = unit->tile_y;
        }
        if (do_fire) {
            FUN_0040e090(unit->map, item->field_1c, unit->field_1c0, proj_flags,
                         sx, sy, target_x, target_y, angle,
                         p_tile_x, p_tile_y, p_1f4, p_1f8);
            unit->action->last_time = now;
            if (FUN_00425b60(unit, unit->action) == 0) {
                unit->action->flags &= ~2;
                unit->action = 0;
                unit->field_3bc = 0;
            }
        }
        FUN_00418490(unit);
        unit->field_2c8 = now;
    } else {
        FUN_00418490(unit);
    }
}
