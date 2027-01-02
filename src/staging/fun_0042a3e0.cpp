/* Unused here; kept because MSVC 4.1 register choice depends on the symbol table. */
#include <string.h>

#include "hexplore_types.h"

typedef struct Fun0042a3e0Skill {
    u32 flags;
    s32 id;
    s32 unknown_08;
    s32 unknown_0c;
} Fun0042a3e0Skill;

typedef struct Fun0042a3e0Item {
    s32 id;
    s32 count;
    s32 unknown_08;
} Fun0042a3e0Item;

typedef struct Fun0042a3e0Unit {
    u32 flags;
    u8 reserved_004[0x1d8];
    void *world;
    u8 reserved_1e0[0x20];
    s32 angle;
    u8 reserved_204[0xac];
    s32 tile_x;
    s32 tile_y;
    u8 reserved_2b8[0x20];
    Fun0042a3e0Skill skills[8];
    Fun0042a3e0Skill *selected;
    Fun0042a3e0Item items[8];
    Fun0042a3e0Item *held;
    u8 reserved_3c0[0x10];
} Fun0042a3e0Unit;

typedef struct Fun0042a3e0Kind {
    u8 reserved_00[0x0c];
    u32 flags;
    u8 reserved_10[0x2c];
} Fun0042a3e0Kind;

extern "C" {

extern u32 DAT_004e5fc4;
extern s32 DAT_004e5fbc;
extern s32 DAT_004e5fc0;
extern s32 DAT_004e60c8;
extern s32 DAT_004e5f58;
extern s32 DAT_004dbcf4;
extern Fun0042a3e0Unit DAT_0044e400[];
extern Fun0042a3e0Kind DAT_004d70e8[];

extern s32 FUN_00419900(s32 expected_id, u32 flag_mask, s32 expected_key);
extern void FUN_004121b0(s32 owner, s32 type, s32 id, s32 count, s32 mode, s32 extra);
extern s32 FUN_0040a650(s32 handle, s32 id);
extern s32 FUN_0041dc60(Fun0042a3e0Unit *unit, s32 slot);
extern s32 FUN_00425b30(Fun0042a3e0Unit *unit, Fun0042a3e0Skill *skill);
extern void FUN_00416d70(void);
extern void FUN_00415d90(s32 *x, s32 *y, s32 angle);
extern u8 FUN_00423990(void *world, s32 x, s32 y);
extern s32 FUN_00425e10(void *world, s32 x, s32 y);
extern void FUN_00425e60(void *world, Fun0042a3e0Kind *kind, s32 mode, s32 value, s32 x, s32 y);

static __inline s32 Fun0042a3e0CursorX(void)
{
    return DAT_004e5fbc;
}

static __inline s32 Fun0042a3e0CursorY(void)
{
    return DAT_004e5fc0;
}

// @hexplore 0x0042a3e0
// src: EXE 0x0042a3e0
void FUN_0042a3e0(s32 unused, s32 value)
{
    s32 x = Fun0042a3e0CursorX();
    s32 y = Fun0042a3e0CursorY();
    s32 index;
    s32 slot;
    s32 tile_x;
    s32 tile_y;

    index = FUN_00419900(0, 8, value);
    if (index == -1) {
        DAT_004e5fc4 = 0;
        return;
    }
    Fun0042a3e0Unit *unit = &DAT_0044e400[index];
    if ((unit->flags & 0x1410) || !(unit->flags & 1)) {
        DAT_004e5fc4 = 0;
        return;
    }
    if (DAT_004e5fc4) {
        DAT_004e60c8 = 0;
    }
    if (x >= 0x1be && x < 0x282 && y >= 0x186 && y < 0x1e0) {
        slot = (x - 0x1be) / 49;
        if (y > 0x1b3) {
            slot += 4;
        }
        if (unit->items[slot].count) {
            FUN_004121b0(DAT_004dbcf4, 3, unit->items[slot].id, unit->items[slot].count, 2, 0);
        }
        if (DAT_004e5fc4 & 1) {
            if (unit->held == 0) {
                if (unit->items[slot].count) {
                    unit->held = &unit->items[slot];
                    FUN_0040a650(DAT_004e5f58, 8);
                }
            } else {
                if (unit->held != &unit->items[slot]) {
                    if (unit->items[slot].count == 0) {
                        unit->items[slot] = *unit->held;
                        unit->held->count = 0;
                        unit->held->unknown_08 = 0;
                        unit->held = 0;
                    } else {
                        /* Swap held and clicked items; MSVC 4.1 only matches when the
                           temporary is accessed through a pointer. */
                        Fun0042a3e0Item temp;
                        Fun0042a3e0Item *saved = &temp;
                        *saved = *unit->held;
                        *unit->held = unit->items[slot];
                        unit->items[slot] = *saved;
                        unit->held = 0;
                    }
                } else {
                    unit->held = 0;
                }
                FUN_0040a650(DAT_004e5f58, 9);
            }
            DAT_004e5fc4 = 0;
        }
        if (DAT_004e5fc4 & 2) {
            if (unit->items[slot].count) {
                u32 kind_flags = DAT_004d70e8[unit->items[slot].id].flags;

                if (kind_flags & 0x3840) {
                    if (!FUN_0041dc60(unit, slot)) {
                        FUN_0040a650(DAT_004e5f58, 0xf);
                    }
                } else if ((kind_flags & 8) && FUN_0041dc60(unit, slot)) {
                    FUN_0040a650(DAT_004e5f58, 0xa);
                } else {
                    FUN_0040a650(DAT_004e5f58, 0xf);
                }
            }
            DAT_004e5fc4 = 0;
            return;
        }
    } else if (x >= 0 && x < 0xd4 && y >= 0x186 && y < 0x1e0) {
        Fun0042a3e0Skill *skill;

        slot = x / 53;
        if (y > 0x1b3) {
            slot += 4;
        }
        skill = &unit->skills[slot];
        if (skill->flags) {
            FUN_004121b0(DAT_004dbcf4, 3, unit->skills[slot].id, 0, 0, 0);
        }
        if (DAT_004e5fc4 & 1) {
            if (skill->flags && (DAT_004d70e8[skill->id].flags & 8)) {
                FUN_0040a650(DAT_004e5f58, 0xf);
            }
            if (unit->selected == skill) {
                if (skill->flags & 2) {
                    skill->flags &= ~2;
                    unit->selected = 0;
                    FUN_0040a650(DAT_004e5f58, 0xb);
                }
            } else if (skill->flags && !(skill->flags & 2)) {
                if (FUN_00425b30(unit, skill)) {
                    FUN_00416d70();
                    skill->flags |= 2;
                    if (unit->selected) {
                        unit->selected->flags &= ~2;
                    }
                    unit->selected = skill;
                    FUN_0040a650(DAT_004e5f58, 0xa);
                } else {
                    FUN_0040a650(DAT_004e5f58, 0xf);
                }
            }
            DAT_004e5fc4 = 0;
        }
        if (DAT_004e5fc4 & 2) {
            if (unit->skills[slot].flags) {
                Fun0042a3e0Kind *kind = &DAT_004d70e8[unit->skills[slot].id];

                if (!(kind->flags & 8)) {
                    u32 tile;

                    tile_x = unit->tile_x;
                    tile_y = unit->tile_y;
                    FUN_00415d90(&tile_x, &tile_y, unit->angle);
                    tile = FUN_00423990(unit->world, tile_x, tile_y);
                    if (!(tile & 0xfb)
                        && !FUN_00425e10(unit->world, tile_x, tile_y)) {
                        if (!(unit->flags & 0x20)) {
                            FUN_00425e60(unit->world, kind, 1, unit->skills[slot].unknown_0c,
                                         tile_x, tile_y);
                        }
                        if (unit->selected == &unit->skills[slot]) {
                            unit->selected = 0;
                        }
                        unit->skills[slot].flags = 0;
                        unit->skills[slot].unknown_0c = 0;
                        unit->skills[slot].id = 0;
                        FUN_0040a650(DAT_004e5f58, 2);
                    } else {
                        FUN_0040a650(DAT_004e5f58, 0xf);
                    }
                } else {
                    FUN_0040a650(DAT_004e5f58, 0xf);
                }
            }
            DAT_004e5fc4 = 0;
            return;
        }
    } else {
        DAT_004e5fc4 = 0;
    }
}

}
