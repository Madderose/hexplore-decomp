#include "hexplore_types.h"

typedef struct Fun0041cb50Def {
    u32 flags;
    u32 user_mask;
    u8 reserved_08[0x14];
    s32 stack_id;
    u8 reserved_20[0x1c];
} Fun0041cb50Def;

typedef struct Fun0041cb50Slot {
    s32 used;
    s32 type;
    s32 reserved_08;
    s32 count;
} Fun0041cb50Slot;

typedef struct Fun0041cb50Entry {
    s32 type;
    s32 count;
    s32 amount;
} Fun0041cb50Entry;

typedef struct Fun0041cb50Owner {
    u8 reserved_000[0x0c];
    u32 user_mask;
    u8 reserved_010[0x2c8];
    Fun0041cb50Slot slots[8];
    u8 reserved_358[0x04];
    Fun0041cb50Entry entries[8];
    Fun0041cb50Entry *selected;
} Fun0041cb50Owner;

extern Fun0041cb50Def DAT_004d70f4[];

// @hexplore 0x0041cb50
// src: EXE 0x0041cb50
void FUN_0041cb50(Fun0041cb50Owner *owner)
{
    Fun0041cb50Slot *slot;
    Fun0041cb50Entry *entry;
    Fun0041cb50Entry *other;
    s32 i;
    s32 j;

    slot = owner->slots;
    for (i = 0; i < 8; i++, slot++) {
        if (slot->used) {
            if ((DAT_004d70f4[slot->type].flags & 2)
                && !(owner->user_mask & DAT_004d70f4[slot->type].user_mask)) {
                slot->used = 0;
                slot->type = 0;
                slot->count = 0;
            }
            if (slot->used && (DAT_004d70f4[slot->type].flags & 2)
                && DAT_004d70f4[slot->type].stack_id != -1) {
                for (j = 0; j < 8; j++) {
                    entry = &owner->entries[j];
                    if (entry->count) {
                        if (DAT_004d70f4[slot->type].stack_id == entry->type) {
                            slot->count += entry->count;
                            entry->count = 0;
                            entry->amount = 0;
                            if (slot->count > 999) {
                                slot->count = 999;
                            }
                        } else if ((DAT_004d70f4[entry->type].flags & 2)
                                   && DAT_004d70f4[entry->type].stack_id != -1
                                   && DAT_004d70f4[slot->type].stack_id
                                          == DAT_004d70f4[entry->type].stack_id) {
                            slot->count += entry->amount;
                            if (slot->count > 999) {
                                slot->count = 999;
                            }
                            entry->count = 0;
                            entry->amount = 0;
                        }
                    }
                }
            }
        }
    }

    for (i = 0; i < 8; i++) {
        entry = &owner->entries[i];
        if (entry->count && (DAT_004d70f4[entry->type].flags & 2)
            && DAT_004d70f4[entry->type].stack_id != -1) {
            for (j = 0; j < 8; j++) {
                other = &owner->entries[j];
                if (other->count && DAT_004d70f4[entry->type].stack_id == other->type) {
                    entry->amount += other->count;
                    if (entry->amount > 999) {
                        entry->amount = 999;
                    }
                    other->count = 0;
                    other->amount = 0;
                }
            }
        }
    }

    if (owner->selected && owner->selected->count == 0) {
        owner->selected = 0;
    }
}
