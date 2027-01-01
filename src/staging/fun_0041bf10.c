#include "hexplore_types.h"

typedef struct Fun0041bf10Other {
    u32 flags;
    u32 flags_04;
    s32 field_08;
    u8 reserved_0c[0x158];
} Fun0041bf10Other;

typedef struct Fun0041bf10Map {
    u8 reserved_00[0x6c];
    Fun0041bf10Other *others;
} Fun0041bf10Map;

typedef struct Fun0041bf10Action {
    u32 flags;
    s32 type;
} Fun0041bf10Action;

typedef struct Fun0041bf10Slot {
    s32 used;
    s32 type;
    s32 points;
    s32 field_0c;
} Fun0041bf10Slot;

typedef struct Fun0041bf10Stack {
    s32 type;
    s32 count;
    s32 field_08;
} Fun0041bf10Stack;

typedef struct Fun0041bf10Item {
    u8 reserved_00[0x0c];
    u32 flags_0c;
    u8 reserved_10[0x0c];
    s32 type_index;
    u8 reserved_20[0x1c];
} Fun0041bf10Item;

typedef struct Fun0041bf10TypeInfo {
    u32 flags;
    u8 reserved_04[0x5c];
} Fun0041bf10TypeInfo;

typedef struct Fun0041bf10Unit {
    u32 flags;
    s32 field_004;
    u8 reserved_008[0x1a8];
    u32 damage_mask;
    u8 reserved_1b4[0x14];
    s32 health;
    u8 reserved_1cc[0x04];
    s32 sound_id;
    s32 sound_state;
    u8 reserved_1d8[0x04];
    Fun0041bf10Map *map;
    u8 reserved_1e0[0x10];
    u32 flags_1f0;
    u8 reserved_1f4[0xbc];
    s32 tile_x;
    s32 tile_y;
    s32 state;
    u8 reserved_2bc[0x08];
    s32 react_time;
    s32 sound_time;
    u8 reserved_2cc[0x0c];
    Fun0041bf10Slot slots[8];
    Fun0041bf10Action *action;
    Fun0041bf10Stack stacks[8];
} Fun0041bf10Unit;

extern Fun0041bf10Item DAT_004d70e8[];
extern Fun0041bf10TypeInfo DAT_004401a8[];
extern u32 DAT_004e60c0;
extern u32 DAT_004e6098;
extern s32 DAT_004e5f58;

extern s32 FUN_00416d70(void);
extern s32 FUN_0041d900(Fun0041bf10Unit *unit);
extern void FUN_00419a20(Fun0041bf10Unit *unit, s32 command, s32 target, s32 mode);
extern void FUN_0040a680(Fun0041bf10Map *map, s32 sound, s32 kind, s32 *state,
                         s32 x, s32 y, s32 flags);
extern void FUN_0041bdb0(Fun0041bf10Unit *unit);
extern void FUN_00425ba0(Fun0041bf10Map *map, s32 x, s32 y, Fun0041bf10Item *item,
                         s32 count, s32 value, s32 mode);
extern void FUN_00418700(Fun0041bf10Unit *unit);
extern void FUN_0041c360(Fun0041bf10Unit *unit);

// @hexplore 0x0041bf10
// src: EXE 0x0041bf10
s32 FUN_0041bf10(Fun0041bf10Unit *unit, u32 source, s32 damage, u32 damage_type)
{
    s32 result;
    s32 now;
    s32 count;
    s32 play_sound;
    s32 share;
    s32 i;
    Fun0041bf10Slot *slot;
    Fun0041bf10Stack *stack;

    result = 0;
    play_sound = 0;
    if ((unit->flags & 0x1c00) || !(unit->flags & 1)) {
        return 0;
    }
    now = FUN_00416d70();
    if (unit->react_time + 700 <= now && unit->state != 10 && unit->state != 12
        && unit->state != 13 && (source & 0x40000000)) {
        Fun0041bf10Other *other = &unit->map->others[source & 0x3ffffff];

        if (other->flags & 1) {
            if (unit->sound_time + 10000 < now) {
                play_sound = 1;
            }
            if (!(other->flags_04 & 0x10)) {
                if (unit->action != 0) {
                    if (DAT_004401a8[DAT_004d70e8[unit->action->type].type_index].flags
                        & 0x10) {
                        FUN_00419a20(unit, 10, unit->field_004, 1);
                    } else {
                        FUN_00419a20(unit, 12, other->field_08, 0);
                    }
                } else if (FUN_0041d900(unit)) {
                    FUN_00419a20(unit, 12, other->field_08, 0);
                }
            }
        }
    }
    if (play_sound != 0) {
        FUN_0040a680(unit->map, unit->sound_id, 1, &unit->sound_state,
                     unit->tile_x, unit->tile_y, 0);
        unit->sound_time = now;
    }

    if (damage_type & unit->damage_mask) {
        if (damage > 0 && !(unit->flags & 0x10000) && DAT_004e60c0 == 0) {
            result = 1;
        }
        if (result == 1 && (source & 0x40000000)) {
            FUN_0041bdb0(unit);
        }
        count = 0;
        if (result == 1) {
            for (i = 0; i < 8; i++) {
                if (unit->slots[i].used != 0
                    && (DAT_004d70e8[unit->slots[i].type].flags_0c & 8)) {
                    count++;
                }
            }
            if (count > 0) {
                share = damage / (count + 1);
                for (i = 0; i < 8; i++) {
                    slot = &unit->slots[i];
                    if (slot->used != 0 && (DAT_004d70e8[slot->type].flags_0c & 8)) {
                        slot->points -= share;
                        if (slot->points <= 0) {
                            slot->used = 0;
                        }
                        count++;
                    }
                }
            }
        }
        if (damage < 0) {
            unit->health -= damage;
        } else if (!(unit->flags & 0x10000) && DAT_004e60c0 == 0) {
            unit->health -= count != 0 ? share : damage;
        }
        if (unit->health <= 0) {
            unit->health = 0;
            if ((DAT_004e6098 & 2) || DAT_004e6098 == 0) {
                FUN_00425ba0(unit->map, unit->tile_x, unit->tile_y, 0, 0, 0, 1);
                for (i = 0, stack = unit->stacks; i < 8; i++, stack++) {
                    if (stack->count != 0) {
                        FUN_00425ba0(unit->map, unit->tile_x, unit->tile_y,
                                     &DAT_004d70e8[stack->type], stack->count,
                                     stack->field_08, 3);
                        stack->count = 0;
                        stack->field_08 = 0;
                    }
                }
                for (i = 0, slot = unit->slots; i < 8; i++, slot++) {
                    if (slot->used != 0) {
                        if (!(DAT_004d70e8[slot->type].flags_0c & 8)) {
                            FUN_00425ba0(unit->map, unit->tile_x, unit->tile_y,
                                         &DAT_004d70e8[slot->type], 1,
                                         slot->field_0c, 3);
                        }
                        slot->used = 0;
                        slot->field_0c = 0;
                    }
                }
                FUN_00425ba0(unit->map, unit->tile_x, unit->tile_y, 0, 0, 0, 2);
            }
            FUN_00418700(unit);
        }
        FUN_0041c360(unit);
    } else if (damage > 0) {
        FUN_0040a680(unit->map, DAT_004e5f58, 7, &unit->sound_state,
                     unit->tile_x, unit->tile_y, 0);
    }
    if ((unit->flags & 0x10000) && (source & 0x40000000) && damage > 0) {
        FUN_0040a680(unit->map, DAT_004e5f58, 7, &unit->sound_state,
                     unit->tile_x, unit->tile_y, 0);
    }
    if (result == 1 && (unit->flags & 1)) {
        unit->flags_1f0 |= 2;
    }
    return result;
}
