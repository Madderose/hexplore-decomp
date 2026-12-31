#include "hexplore_types.h"

struct Fun00411820Item {
    s32 field_00;
    u8 pad_04[0x5c];
};

struct Fun00411820Owner {
    u8 pad_00[0x64];
    struct Fun00411820Item *items;
    s32 item_count;
};

extern void FUN_00411860(struct Fun00411820Owner *owner, struct Fun00411820Item *item);

// @hexplore 0x00411820
// src: EXE 0x00411820
void FUN_00411820(struct Fun00411820Owner *owner)
{
    s32 index;
    struct Fun00411820Item *item;

    item = owner->items;
    if (item != 0) {
        for (index = 0; index < owner->item_count; index++) {
            if (item->field_00 != 0) {
                FUN_00411860(owner, item);
            }
            item++;
        }
    }
}
