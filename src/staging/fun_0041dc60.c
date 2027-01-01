#include "hexplore_types.h"

struct Fun0041dc60Item {
    s32 type;
    s32 count;
    s32 extra;
};

struct Fun0041dc60State {
    s32 mode;
    s32 type;
    s32 value;
    s32 field_0c;
};

struct Fun0041dc60Unit {
    u32 flags;
    u8 unknown_004[0x00c - 0x004];
    u32 class_mask;
    s32 owner;
    u8 unknown_014[0x1c8 - 0x014];
    s32 health;
    u8 unknown_1cc[0x2cc - 0x1cc];
    s32 until_2cc;
    s32 until_2d0;
    s32 until_2d4;
    struct Fun0041dc60State states[8];
    u8 unknown_358[0x35c - 0x358];
    struct Fun0041dc60Item items[8];
    struct Fun0041dc60Item *action;
};

struct Fun0041dc60Def {
    u8 unknown_00[0x0c];
    u32 flags;
    u32 class_mask;
    u8 unknown_14[0x24 - 0x14];
    s32 state_index;
    u8 unknown_28[0x2c - 0x28];
    s32 value;
    u8 unknown_30[0x34 - 0x30];
    s32 duration;
    u8 unknown_38[0x3c - 0x38];
};

extern struct Fun0041dc60Def DAT_004d70e8[];
extern s32 DAT_004e5f58;
extern s32 DAT_004e5fe4;
extern s32 FUN_00416d70(void);
extern void FUN_0041c360(struct Fun0041dc60Unit *unit);
extern void FUN_0040a650(s32 handle, s32 id);

#define CONSUME_SLOT(unit, slot)                            \
    if (--(unit)->items[slot].count == 0) {                 \
        if ((unit)->action == &(unit)->items[slot]) {       \
            (unit)->action = 0;                             \
        }                                                   \
    }

static __inline void play_for_local(struct Fun0041dc60Unit *unit, s32 sound)
{
    if (unit->owner == DAT_004e5fe4 && !(unit->flags & 0x20)) {
        FUN_0040a650(DAT_004e5f58, sound);
    }
}

// @hexplore 0x0041dc60
// src: EXE 0x0041dc60
s32 FUN_0041dc60(struct Fun0041dc60Unit *unit, s32 slot)
{
    struct Fun0041dc60Item *item = &unit->items[slot];
    struct Fun0041dc60Def *def = &DAT_004d70e8[item->type];
    s32 now = FUN_00416d70();

    if (def->flags & 0x40) {
        unit->health += DAT_004d70e8[item->type].value;
        FUN_0041c360(unit);
        CONSUME_SLOT(unit, slot);
        play_for_local(unit, 0x21);
        return 1;
    }
    if (def->flags & 0x800) {
        unit->flags |= 0x20000;
        unit->until_2cc = def->duration * 100 + now;
        CONSUME_SLOT(unit, slot);
        play_for_local(unit, 0x22);
        return 1;
    }
    if (def->flags & 0x1000) {
        unit->flags |= 0x40000;
        unit->until_2d0 = def->duration * 100 + now;
        CONSUME_SLOT(unit, slot);
        play_for_local(unit, 0x23);
        return 1;
    }
    if (def->flags & 0x2000) {
        unit->flags |= 0x80000;
        unit->until_2d4 = def->duration * 100 + now;
        CONSUME_SLOT(unit, slot);
        play_for_local(unit, 0x24);
        return 1;
    }
    if ((def->flags & 8) && (unit->class_mask & def->class_mask)) {
        struct Fun0041dc60State *state = &unit->states[def->state_index];

        if (state->mode == 0) {
            state->mode = 3;
            state->value = def->value;
            state->type = item->type;
            if (item->count == 1) {
                item->count = 0;
                if (unit->action == item) {
                    unit->action = 0;
                }
            } else {
                item->count--;
            }
            return 1;
        }
    }
    return 0;
}
