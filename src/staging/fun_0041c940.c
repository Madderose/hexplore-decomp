#include <stdlib.h>
#include <string.h>

#include "hexplore_types.h"

struct Fun0041c940Slot {
    s32 type_index;
    s32 count;
    s32 charges;
};

struct Fun0041c940Object {
    u8 reserved_000[0x35c];
    struct Fun0041c940Slot slots[8];
};

struct Fun0041c940Record {
    u32 flags;
    u8 reserved_004[0x18];
    s32 value;
    u8 reserved_020[0x1c];
};

extern struct Fun0041c940Record DAT_004d70f4[];

// @hexplore 0x0041c940
// src: EXE 0x0041c940
s32 FUN_0041c940(struct Fun0041c940Object* object, s32 type_index, s32 amount, s32 charges_each)
{
    s32 i;
    struct Fun0041c940Slot* free_slot;
    struct Fun0041c940Slot* slot = object->slots;

    for (i = 0, free_slot = 0; i < 8; slot++, i++) {
        if (slot->count == 0) {
            if (free_slot == 0) {
                free_slot = slot;
            }
        } else if (slot->type_index == type_index) {
            if (slot->count < 999) {
                if ((DAT_004d70f4[type_index].flags & 2) && DAT_004d70f4[type_index].value != -1) {
                    slot->charges += charges_each * amount;
                    if (slot->charges > 999) {
                        slot->charges = 999;
                    }
                } else {
                    slot->count += amount;
                }
                if (slot->count > 999) {
                    amount = amount - slot->count + 999;
                    slot->count = 999;
                }
                return amount;
            }
            return 0;
        }
    }
    if (free_slot != 0) {
        free_slot->count = amount;
        free_slot->type_index = type_index;
        free_slot->charges = charges_each * amount;
        return amount;
    }
    return 0;
}
