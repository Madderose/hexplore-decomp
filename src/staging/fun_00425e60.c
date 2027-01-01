#include <windows.h>
#include <stdio.h>
#include "hexplore_types.h"

typedef struct Fun00425e60Entry {
    s32 field_00;
    s32 field_04;
    s32 field_08;
    u16 field_0c;
    u16 field_0e;
    u16 field_10;
    u8 field_12;
    u8 field_13;
} Fun00425e60Entry;

typedef struct Fun00425e60Item {
    s32 field_00;
    u8 unknown_04[0x08];
    u32 flags_0c;
    u8 unknown_10[0x4a];
    u16 field_5a;
    u8 unknown_5c[0x2c];
} Fun00425e60Item;

typedef struct Fun00425e60Container {
    u8 unknown_00[0x38];
    Fun00425e60Entry* entries;
    s32 entry_count;
    u8 unknown_40[0x10];
    Fun00425e60Item* items;
} Fun00425e60Container;

typedef struct Fun00425e60TableRow {
    s32 field_00;
    u8 unknown_04[0x38];
} Fun00425e60TableRow;

extern Fun00425e60TableRow DAT_004d7100[];

extern void FUN_004262a0(Fun00425e60Container* container);
extern void FUN_00409990(
    Fun00425e60Container* container,
    u32 pos_x,
    u32 pos_y,
    s32* out_type,
    s32* out_index);
extern void FUN_00417900(
    Fun00425e60Container* container,
    Fun00425e60Item* item,
    s32 value,
    u32 pos_x,
    u32 pos_y);

// @hexplore 0x00425e60
// src: EXE 0x00425e60
s32 FUN_00425e60(
    Fun00425e60Container* container,
    const s32* arg1,
    s32 arg2,
    s32 arg3,
    s32 arg4,
    s32 arg5)
{
    s32 index;
    Fun00425e60Entry* entry;
    s32 target_type;
    s32 target_index;
    Fun00425e60Item* item;

    for (;;) {
        entry = container->entries;
        for (index = 0; index < container->entry_count; index++) {
            if (entry->field_0c == 0xffff) {
                goto found_slot;
            }
            entry++;
        }
        FUN_004262a0(container);
    }

found_slot:

    entry->field_0c = (u16)*arg1;
    entry->field_04 = arg2 & 0xffff;
    entry->field_0e = (u16)arg4;
    entry->field_10 = (u16)arg5;
    entry->field_12 = 0;
    entry->field_00 = 0;
    entry->field_13 = 0x10;
    entry->field_08 = arg3;

    FUN_00409990(container, entry->field_0e, entry->field_10, &target_type, &target_index);
    if (target_type == 2) {
        item = &container->items[target_index];
        if (item->field_00 != 0 && !(item->flags_0c & 0x4000u) && item->field_5a != 0) {
            FUN_00417900(
                container,
                item,
                DAT_004d7100[entry->field_0c].field_00 * entry->field_04,
                entry->field_0e,
                entry->field_10);
        }
    }
    return 1;
}
