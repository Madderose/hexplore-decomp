#include "hexplore_types.h"

typedef struct Fun0041ca20Record {
    s32 type_index;
    u8 unknown_04[0x08];
    u32 flags;
    u8 unknown_10[0x04];
    s32 rank;
    u8 unknown_18[0x0c];
    s32 slot_index;
    s32 stack_kind;
    s32 initial_value;
    u8 unknown_30[0x0c];
} Fun0041ca20Record;

typedef struct Fun0041ca20Slot {
    u32 flags;
    s32 type_index;
    s32 timestamp;
    s32 amount;
} Fun0041ca20Slot;

typedef struct Fun0041ca20Owner {
    u8 unknown_000[0x2d8];
    Fun0041ca20Slot slots[1];
} Fun0041ca20Owner;

extern Fun0041ca20Record DAT_004d70e8[];
extern s32 FUN_00416d70(void);

static __inline void add_amount(Fun0041ca20Slot *slot, s32 count, s32 unit)
{
    s32 total = slot->amount;

    total += count * unit;
    slot->amount = total;
    if (slot->amount > 999) {
        slot->amount = 999;
    }
}

// @hexplore 0x0041ca20
// src: EXE 0x0041ca20
s32 FUN_0041ca20(Fun0041ca20Owner *owner, s32 index, s32 count, s32 unit)
{
    Fun0041ca20Record *record;
    Fun0041ca20Slot *slot;
    s32 replace;
    Fun0041ca20Record *current;

    record = &DAT_004d70e8[index];
    slot = &owner->slots[record->slot_index];
    replace = 0;
    if (slot->flags == 0) {
        replace = 1;
    } else {
        if (record->flags & 8) {
            return 0;
        }
        current = &DAT_004d70e8[slot->type_index];
        if (record->type_index != DAT_004d70e8[slot->type_index].type_index) {
            if (record->rank >= current->rank) {
                replace = 1;
            }
        } else if (record->stack_kind != -1) {
            add_amount(slot, count, unit);
            return count;
        }
    }
    if (!replace) {
        return 0;
    }
    if (record->flags & 8) {
        slot->flags = 3;
        slot->timestamp = record->initial_value;
        slot->type_index = record->type_index;
        slot->amount = 0;
        return 1;
    }
    slot->timestamp = FUN_00416d70();
    if (record->stack_kind != -1) {
        add_amount(slot, count, unit);
        slot->flags |= 1;
        slot->type_index = record->type_index;
        return count;
    }
    slot->flags |= 1;
    slot->type_index = record->type_index;
    return 1;
}
