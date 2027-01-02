/* <process.h> is unused; it is kept for the MSVC 4.1 symbol-table context,
   which sets the operand order of the loop-bottom compare. */
#include <process.h>
#include "hexplore_types.h"

struct Fun0041c410Slot {
    s32 field_00;
    s32 count;
    s32 charges;
    u16 type;
    u16 x;
    u16 y;
    u8 byte_12;
    u8 byte_13;
};

struct Fun0041c410Cell {
    u8 reserved_00[0x0c];
    u32 flags_0c;
    u8 reserved_10[0x78];
};

struct Fun0041c410Map {
    u8 reserved_00[0x38];
    struct Fun0041c410Slot* slots;
    s32 slot_count;
    u8 reserved_40[0x10];
    struct Fun0041c410Cell* cells;
};

struct Fun0041c410Action {
    s32 field_00;
    s32 field_04;
};

struct Fun0041c410Sub {
    u32 flags;
};

struct Fun0041c410Obj {
    u32 flags;
    u8 reserved_004[0x1d8];
    struct Fun0041c410Map* map;
    u8 reserved_1e0[0x178];
    struct Fun0041c410Sub* sub;
    u8 reserved_35c[0x60];
    struct Fun0041c410Action* action;
};

struct Fun0041c410Item {
    s32 type;
    s32 field_04;
    s32 charges;
};

struct Fun0041c410Record {
    u32 flags;
    u8 reserved_04[0x08];
    s32 field_0c;
    u8 reserved_10[0x04];
    s32 field_14;
    u8 reserved_18[0x04];
    s32 value;
    u8 reserved_20[0x1c];
};

extern struct Fun0041c410Record DAT_004d70f4[];
extern s32 DAT_004e5f58;

extern u8 FUN_00423990(struct Fun0041c410Map* map, s32 x, s32 y);
extern void FUN_00409990(struct Fun0041c410Map* map, s32 x, s32 y, u32* out_flags, s32* out_cell);
extern void FUN_004262a0(struct Fun0041c410Map* map);
extern void FUN_00417900(struct Fun0041c410Map* map, struct Fun0041c410Cell* cell, s32 amount, s32 x, s32 y);
extern s32 FUN_00425b30(struct Fun0041c410Obj* obj, struct Fun0041c410Sub* sub);
extern void FUN_0040a680(struct Fun0041c410Map* map, s32 ctx, s32 kind, s32 zero0, s32 x, s32 y, s32 zero1);

// @hexplore 0x0041c410
// src: EXE 0x0041c410
s32 FUN_0041c410(struct Fun0041c410Obj* obj, struct Fun0041c410Item* item, s32 x, s32 y)
{
    s32 i;
    struct Fun0041c410Map* map;
    struct Fun0041c410Slot* slot;
    struct Fun0041c410Slot* free_slot;
    struct Fun0041c410Cell* cell;
    u32 out_flags;
    s32 out_cell;
    s32 item_type;
    s32 count;
    s32 added;
    s32 old_count;

    if (item == 0) {
        return 0;
    }

    map = obj->map;
    if (FUN_00423990(map, x, y) & 0xfb) {
        return 0;
    }

    FUN_00409990(map, x, y, &out_flags, &out_cell);
    if (out_flags & 1) {
        return 0;
    }

    item_type = item->type;
    count = DAT_004d70f4[item_type].field_14;
    if (count > obj->action->field_04) {
        count = obj->action->field_04;
    }

    added = 0;
    free_slot = 0;
    slot = map->slots;
    if (!(obj->flags & 0x20)) {
        for (i = 0; i < map->slot_count; slot++, i++) {
            if (slot->type == 0xffff) {
                if (free_slot == 0) {
                    free_slot = slot;
                }
            } else if (slot->type == item_type && slot->x == x && slot->y == y) {
                added = 1;
                if ((DAT_004d70f4[slot->type].flags & 2) && DAT_004d70f4[slot->type].value != -1) {
                    slot->charges += item->charges;
                    if (slot->charges > 999) {
                        slot->charges = 999;
                    }
                } else {
                    slot->count += count;
                }
                slot->byte_13 = 0x10;
                break;
            }
        }
        if (!added && free_slot == 0) {
            old_count = map->slot_count;
            FUN_004262a0(obj->map);
            free_slot = &map->slots[old_count];
        }
        if (!added && free_slot != 0) {
            free_slot->type = (u16)item->type;
            free_slot->count = count;
            free_slot->x = (u16)x;
            free_slot->y = (u16)y;
            free_slot->field_00 = 0;
            free_slot->byte_12 = 0;
            free_slot->byte_13 = 0x10;
            free_slot->charges = item->charges;
            added = 1;
        }
    } else {
        added = 1;
    }

    if (added == 1) {
        if (!(obj->flags & 0x20) && (out_flags & 2)) {
            cell = &map->cells[out_cell];
            if (!(cell->flags_0c & 0x4000)) {
                FUN_00417900(map, cell, DAT_004d70f4[item->type].field_0c * count, x, y);
            }
        }
        obj->action->field_04 -= count;
        if (obj->sub != 0 && FUN_00425b30(obj, obj->sub) == 0) {
            obj->sub->flags &= ~2;
            obj->sub = 0;
        }
        obj->action = 0;
        FUN_0040a680(map, DAT_004e5f58, 2, 0, x, y, 0);
    }

    return added;
}
