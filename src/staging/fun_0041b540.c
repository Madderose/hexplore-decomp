#include "hexplore_types.h"

typedef struct Fun0041b540Skill {
    u32 flags;
    s32 id;
    s32 last_time;
} Fun0041b540Skill;

typedef struct Fun0041b540Object {
    u32 flags;
    u8 reserved_004[0x5c];
    s32 unknown_060;
    u8 reserved_064[0x24];
    s32 unknown_088;
    s32 unknown_08c;
    u8 reserved_090[0xac];
    s32 tile_x;
    s32 tile_y;
    u8 reserved_144[0x20];
} Fun0041b540Object;

typedef struct Fun0041b540World {
    u8 reserved_00[0x6c];
    Fun0041b540Object *objects;
} Fun0041b540World;

typedef struct Fun0041b540Unit {
    u32 flags;
    u32 reserved_004;
    u32 unknown_008;
    u8 reserved_00c[0x0c];
    u32 unknown_018;
    u8 reserved_01c[0x1a4];
    s32 unknown_1c0;
    u8 reserved_1c4[0x18];
    Fun0041b540World *world;
    u8 reserved_1e0[0x14];
    s32 unknown_1f4;
    s32 unknown_1f8;
    u8 reserved_1fc[0x04];
    s32 angle;
    u8 reserved_204[0x3c];
    s32 position_x;
    s32 position_y;
    u8 reserved_248[0x68];
    s32 tile_x;
    s32 tile_y;
    s32 action;
    s32 action_index;
    s32 action_kind;
    s32 last_time;
    u8 reserved_2c8[0x90];
    Fun0041b540Skill *selected;
    u8 reserved_35c[0x60];
    s32 held;
    u8 reserved_3c0[0x10];
} Fun0041b540Unit;

typedef struct Fun0041b540Kind {
    u8 reserved_00[0x0c];
    u32 flags;
    u8 reserved_10[0x0c];
    s32 type_index;
    u8 reserved_20[0x08];
    s32 unknown_28;
    u8 reserved_2c[0x08];
    s32 unknown_34;
    s32 unknown_38;
} Fun0041b540Kind;

typedef struct Fun0041b540TypeInfo {
    u32 flags;
    u32 reserved_04;
    s32 range;
    u8 reserved_0c[0x3c];
    s32 unknown_48;
    u8 reserved_4c[0x14];
} Fun0041b540TypeInfo;

extern Fun0041b540TypeInfo DAT_004401a8[];
extern Fun0041b540Unit DAT_0044e400[];
extern s32 DAT_00453bb4;
extern Fun0041b540Kind DAT_004d70e8[];

extern s32 FUN_004044d0(Fun0041b540World *world, Fun0041b540Unit *unit, s32 x, s32 y);
extern s32 FUN_00405060(Fun0041b540World *world, s32 from_x, s32 from_y, s32 to_x, s32 to_y, u32 flags);
extern s32 FUN_00405200(Fun0041b540World *world, s32 from_x, s32 from_y, s32 to_x, s32 to_y, u32 flags,
                        s32 width);
extern void FUN_0040e090(Fun0041b540World *world, s32 type_index, s32 value, u32 flags, s32 from_x,
                         s32 from_y, s32 to_x, s32 to_y, s32 direction, s32 *target_x,
                         s32 *target_y, s32 *height_x, s32 *height_y);
extern s32 FUN_00415c20(s32 delta_x, s32 delta_y, s32 scale);
extern s32 FUN_00416d70(void);
extern void FUN_00418490(Fun0041b540Unit *unit);
extern void FUN_00418530(Fun0041b540Unit *unit, s32 value, s32 mode);
extern void FUN_00418910(Fun0041b540Unit *unit);
extern u8 FUN_004238d0(Fun0041b540World *world, s32 x, s32 y, u8 value);
extern u8 FUN_00423990(Fun0041b540World *world, s32 x, s32 y);
extern s32 FUN_00425b60(Fun0041b540Unit *unit, Fun0041b540Skill *skill);

static __inline s32 Fun0041b540AtLeastOne(s32 value)
{
    if (value <= 0) {
        value = 1;
    }
    return value;
}

// @hexplore 0x0041b540
// src: EXE 0x0041b540
void FUN_0041b540(Fun0041b540Unit *unit)
{
    /* MSVC 4.1 breaks register ties by symbol order, so the declaration order below matters. */
    Fun0041b540Unit *target;
    Fun0041b540TypeInfo *info;
    s32 full_delay;
    Fun0041b540Kind *kind;
    s32 target_x;
    s32 target_y;
    s32 now;
    s32 distance;
    s32 distance_y;
    s32 ready;
    s32 saved_cell;
    s32 short_delay;
    s32 direction;
    s32 from_x;
    s32 from_y;
    s32 shot_direction;
    u32 shot_flags;
    s32 *follow_x;
    s32 *follow_y;
    s32 *height_x;
    s32 *height_y;
    Fun0041b540Object *map_object;

    now = FUN_00416d70();
    if (unit->selected && !(unit->flags & 0x1080)) {
        DAT_00453bb4 = now;
        kind = &DAT_004d70e8[unit->selected->id];
        info = &DAT_004401a8[kind->type_index];
        if (unit->action == 0xb) {
            target_x = unit->action_index;
            target_y = unit->action_kind;
        }
        if (unit->action == 0xa || unit->action == 0xc) {
            if (unit->action_kind == 0) {
                map_object = &unit->world->objects[unit->action_index];
                if (!(map_object->flags & 1) || (info->flags & 0x10)) {
                    FUN_00418490(unit);
                    return;
                }
                target_x = map_object->tile_x;
                target_y = map_object->tile_y;
            }
            if (unit->action_kind == 1) {
                target = &DAT_0044e400[unit->action_index];
                if (target->world != unit->world || !(target->flags & 1) || !(info->flags & 0x10)) {
                    FUN_00418490(unit);
                    FUN_00418910(unit);
                    return;
                }
                target_x = target->tile_x;
                target_y = target->tile_y;
            }
        }
        distance = unit->tile_x - target_x;
        if (distance < 0) {
            distance = -distance;
        }
        distance_y = unit->tile_y - target_y;
        if (distance_y < 0) {
            distance_y = -distance_y;
        }
        if (distance_y >= distance) {
            distance = distance_y;
        }
        ready = 0;
        if (info->range >= distance) {
            saved_cell = FUN_00423990(unit->world, target_x, target_y);
            FUN_004238d0(unit->world, target_x, target_y, 0);
            if (FUN_00405060(unit->world, unit->tile_x, unit->tile_y, target_x, target_y,
                             unit->unknown_018 & ~0x90) == 1) {
                from_x = unit->tile_x;
                from_y = unit->tile_y;
                if (FUN_00405200(unit->world, from_x, from_y, target_x, target_y,
                                 unit->unknown_018 & ~0x90,
                                 (info->flags & 2) ? info->unknown_48 : 1) == 1) {
                    ready = 1;
                }
            }
            FUN_004238d0(unit->world, target_x, target_y, saved_cell);
        }
        if (ready) {
            if (!(unit->flags & 2)) {
                if (unit->flags & 0x20000) {
                    full_delay = Fun0041b540AtLeastOne(kind->unknown_38 >> 1);
                    short_delay = Fun0041b540AtLeastOne(kind->unknown_34 >> 1);
                } else {
                    full_delay = kind->unknown_38;
                    short_delay = kind->unknown_34;
                }
                if (full_delay * 100 + unit->selected->last_time <= now
                    || (short_delay * 100 + unit->selected->last_time <= now && unit->last_time == now)) {
                    direction = FUN_00415c20((target_x - unit->tile_x) << 4,
                                             (target_y - unit->tile_y) << 4, 0x800);
                    unit->selected->last_time = now;
                    height_x = 0;
                    height_y = 0;
                    follow_x = 0;
                    follow_y = 0;
                    shot_flags = unit->unknown_008 | 0x80000000;
                    shot_direction = 0;
                    from_x = target_x;
                    from_y = target_y;
                    if (unit->flags & 0x40000) {
                        shot_flags |= 0x4000000;
                    }
                    if ((info->flags & 8) && (unit->action == 0xa || unit->action == 0xc)) {
                        height_x = &map_object->unknown_088;
                        height_y = &map_object->unknown_08c;
                        follow_x = &map_object->tile_x;
                        follow_y = &map_object->tile_y;
                        shot_direction = direction;
                    }
                    if (info->flags & 0x10) {
                        height_x = &target->unknown_1f4;
                        height_y = &target->unknown_1f8;
                        follow_x = &target->tile_x;
                        follow_y = &target->tile_y;
                        shot_direction = 0;
                        if (info->flags & 0x20000) {
                            target->flags |= 0x8000;
                        }
                        if (info->flags & 0x40000) {
                            target->flags |= 0x10000;
                        }
                        if (unit->tile_x == target_x && unit->tile_y == target_y) {
                            direction = unit->angle;
                        }
                    }
                    if (info->flags & 2) {
                        from_x = unit->tile_x;
                        from_y = unit->tile_y;
                        shot_direction = direction;
                    }
                    if (info->flags & 1) {
                        shot_direction = direction;
                    }
                    if (unit->action == 0xb) {
                        FUN_00418490(unit);
                    }
                    if (kind->flags & 0x400) {
                        shot_flags |= 0x8000000;
                    }
                    FUN_00418530(unit, direction, -1);
                    FUN_0040e090(unit->world, kind->type_index, unit->unknown_1c0, shot_flags, from_x,
                                 from_y, target_x, target_y, shot_direction, follow_x, follow_y,
                                 height_x, height_y);
                    if (!FUN_00425b60(unit, unit->selected)) {
                        unit->selected->flags &= ~2;
                        unit->selected = 0;
                        unit->held = 0;
                    }
                    if (info->flags & 0x10) {
                        if (kind->unknown_28 != -1) {
                            FUN_00418490(unit);
                            return;
                        }
                    }
                }
            } else {
                FUN_00418910(unit);
                return;
            }
        } else {
            if ((unit->flags & 0x2000) && unit->action == 0xc) {
                FUN_00418490(unit);
                return;
            }
            if ((unit->position_x >> 4) == target_x && (unit->position_y >> 4) == target_y
                && (unit->flags & 2)) {
                return;
            }
            if (unit->last_time + 1000 >= now && (unit->flags & 2)) {
                return;
            }
            if (unit->action == 0xc && unit->action_kind == 0 && map_object->unknown_060 == -1) {
                FUN_00418490(unit);
                FUN_00418910(unit);
                return;
            }
            if (FUN_004044d0(unit->world, unit, target_x << 4, target_y << 4) == 1) {
                unit->last_time = now;
                return;
            }
            FUN_00418490(unit);
            FUN_00418910(unit);
        }
    } else {
        FUN_00418490(unit);
        FUN_00418910(unit);
    }
}
