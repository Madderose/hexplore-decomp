#include <string.h>
#include "hexplore_types.h"

struct Fun0041a1b0Node {
    u32 flags;
    u32 flags_04;
    u8 reserved_008[0x18];
    s32 field_20;
    u8 reserved_024[0x30];
    s32 field_54;
    s32 field_58;
    u8 reserved_05c[0x38];
    s32 field_94;
    u8 reserved_098[0xa4];
    s32 x;
    s32 y;
    u8 reserved_144[0x20];
};

struct Fun0041a1b0Map {
    u8 reserved_000[0x6c];
    struct Fun0041a1b0Node *nodes;
};

struct Fun0041a1b0Unit {
    u32 flags;
    u8 reserved_004[0x08];
    s32 field_0c;
    s32 field_10;
    u8 reserved_014[0x170];
    s32 stats[14];
    s32 field_1bc;
    s32 field_1c0;
    s32 field_1c4;
    u8 reserved_1c8[0x14];
    struct Fun0041a1b0Map *map;
    u8 reserved_1e0[0x20];
    s32 angle;
    u8 reserved_204[0x3c];
    s32 target_x;
    s32 target_y;
    u8 reserved_248[0x68];
    s32 x;
    s32 y;
    u8 reserved_2b8[0x04];
    s32 target_index;
    s32 target_type;
    s32 last_move_time;
    u8 reserved_2c8[0xf8];
    s32 field_3c0;
    s32 field_3c4;
    u8 field_3c8;
    u8 field_3c9;
    u8 field_3ca;
    u8 reserved_3cb[0x05];
};

HEXPLORE_STATIC_ASSERT(sizeof(struct Fun0041a1b0Node) == 0x164, node_is_0x164);
HEXPLORE_STATIC_ASSERT(sizeof(struct Fun0041a1b0Unit) == 0x3d0, unit_is_0x3d0);

extern struct Fun0041a1b0Unit DAT_0044f340[];
extern s32 DAT_004e5fe4;

extern s32 FUN_00416d70(void);
extern void FUN_00418490(struct Fun0041a1b0Unit *unit);
extern void FUN_00418910(struct Fun0041a1b0Unit *unit);
extern s32 FUN_00415c20(s32 dx, s32 dy, s32 scale);
extern void FUN_00419a20(struct Fun0041a1b0Unit *unit, s32 action, s32 index, s32 type);
extern void FUN_00401930(struct Fun0041a1b0Node *node);
extern void FUN_0040dab0(struct Fun0041a1b0Map *map, struct Fun0041a1b0Unit *unit);
extern void FUN_00412b80(s32 arg0);
extern void FUN_0041c360(struct Fun0041a1b0Unit *unit);
extern s32 FUN_004044d0(struct Fun0041a1b0Map *map, struct Fun0041a1b0Unit *unit, s32 x, s32 y);

// @hexplore 0x0041a1b0
// src: EXE 0x0041a1b0
void FUN_0041a1b0(struct Fun0041a1b0Unit *unit)
{
    struct Fun0041a1b0Unit *target;
    struct Fun0041a1b0Node *node;
    s32 tx;
    s32 ty;
    s32 target_type;
    s32 now;
    s32 dx;
    s32 dy;
    s32 dist;
    s32 angle;

    now = FUN_00416d70();
    if (!(unit->flags & 8) || (unit->flags & 0x1000)) {
        FUN_00418490(unit);
        return;
    }

    target_type = unit->target_type;
    if (target_type == 1) {
        node = &unit->map->nodes[unit->target_index];
        if ((node->flags & 1) && !(node->flags & 0x100)) {
            tx = node->x;
            ty = node->y;
        } else {
            FUN_00418490(unit);
            FUN_00418910(unit);
            return;
        }
    }

    if (target_type == 0) {
        target = &DAT_0044f340[unit->target_index];
        if (target->map == unit->map && (target->flags & 1)) {
            tx = target->x;
            ty = target->y;
        } else {
            FUN_00418490(unit);
            FUN_00418910(unit);
            return;
        }
    }

    dx = unit->x - tx;
    if (dx < 0) dx = -dx;
    dy = unit->y - ty;
    if (dy < 0) dy = -dy;
    if (dx <= dy) dx = dy;

    if (dx <= 1) {
        if (!(unit->flags & 2)) {
            if (unit->flags & 0x20) {
                unit->flags |= 0x10;
                return;
            }

            if (target_type == 1) {
                if (!(node->flags & 4)) {
                    unit->flags &= ~0x10;
                    angle = FUN_00415c20((node->x - unit->x) << 4, (node->y - unit->y) << 4, 0x800);
                    node->flags |= 0x100;
                    node->field_54 = 10;
                    node->field_58 = now;
                    if (node->flags_04 & 0x2) {
                        node->field_94 = node->field_20;
                    } else {
                        node->field_94 = (angle + 0x400) & 0x7ff;
                    }
                    unit->angle = angle;
                    FUN_00419a20(unit, 16, unit->target_index, unit->target_type);
                    unit->field_3ca = 0;
                    unit->flags |= 0x400;
                } else {
                    node->field_54 = 10;
                    node->field_58 = now;
                    FUN_00401930(node);
                }
            }

            if (unit->target_type == 0) {
                if (target->flags & 0x400) {
                    FUN_00418490(unit);
                    FUN_00418910(unit);
                    return;
                }
                angle = FUN_00415c20((tx - unit->x) << 4, (ty - unit->y) << 4, 0x800);
                target->flags |= 0x400;
                target->angle = (angle + 0x400) & 0x7ff;
                unit->angle = angle;
                FUN_00419a20(unit, 16, unit->target_index, unit->target_type);
                unit->field_3ca = 0;
                unit->flags |= 0x400;
                unit->field_3c4 = target->field_3c0;
                unit->field_3c9 = 1;
                unit->field_3c8 = 2;
                FUN_0040dab0(unit->map, unit);
                if (unit->field_10 == DAT_004e5fe4) {
                    FUN_00412b80(unit->field_3c4);
                }
                if (unit->field_0c == target->field_0c) {
                    s32 unit_stat;
                    s32 target_stat;
                    target->field_1c4 = unit->field_1c4;
                    target->field_1c0 = unit->field_1c0;
                    target_stat = target->stats[target->field_1c4];
                    unit_stat = unit->stats[unit->field_1c4];
                    if (unit_stat != target_stat) {
                        target->field_1bc = unit->field_1bc * target_stat / unit_stat;
                    } else {
                        target->field_1bc = unit->field_1bc;
                    }
                    FUN_0041c360(target);
                }
            }
        } else {
            FUN_00418910(unit);
            return;
        }
    } else {
        if ((unit->target_x >> 4 != tx || unit->target_y >> 4 != ty || !(unit->flags & 2)) &&
            (unit->last_move_time + 1000 < now || !(unit->flags & 2))) {
            if (FUN_004044d0(unit->map, unit, tx << 4, ty << 4) == 1) {
                unit->last_move_time = now;
                return;
            }
            FUN_00418490(unit);
            FUN_00418910(unit);
        }
    }
}
