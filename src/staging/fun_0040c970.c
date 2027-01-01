#include "hexplore_types.h"

typedef struct Fun0040c970Owner {
    u8 unknown_00[0x14];
    s32 field_14;
} Fun0040c970Owner;

typedef struct Fun0040c970Entry {
    s32 state;
    Fun0040c970Owner *owner;
    s32 type_index;
    s32 field_0c;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1c;
    s32 *field_20;
    s32 *field_24;
    s32 *field_28;
    s32 *field_2c;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3c;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4c;
    s32 field_50;
    s32 field_54;
    s32 field_58;
    s32 field_5c;
    s32 field_60;
    s32 field_64;
    u8 variant;
    u8 reserved_69[3];
} Fun0040c970Entry;

typedef struct Fun0040c970TypeInfo {
    u32 flags;
    u8 unknown_04[0x10];
    s32 values[19];
} Fun0040c970TypeInfo;

extern Fun0040c970Entry DAT_004ddf18[300];
extern Fun0040c970TypeInfo DAT_004401a8[];
extern s32 FUN_00416d70(void);
extern s32 FUN_00416d50(void);

// @hexplore 0x0040c970
// src: EXE 0x0040c970
Fun0040c970Entry *FUN_0040c970(Fun0040c970Owner *owner, s32 type_index, s32 variant)
{
    Fun0040c970Entry *entry = DAT_004ddf18;
    Fun0040c970TypeInfo *info;
    s32 i;
    s32 found = 0;

    for (i = 0; i < 300; entry++, i++) {
        if (entry->state == 0) {
            found = 1;
            break;
        }
    }
    if (found == 1) {
        info = &DAT_004401a8[type_index];
        if (info->flags & 2) {
            entry->state = 9;
        } else if (info->flags & 0x40) {
            entry->state = 0xc;
        } else {
            entry->state = 0xa;
        }
        entry->owner = owner;
        entry->type_index = type_index;
        entry->field_5c = 0;
        entry->field_60 = FUN_00416d70();
        entry->field_64 = FUN_00416d50();
        entry->field_4c = owner->field_14;
        entry->field_0c = -1;
        entry->field_10 = info->values[variant];
        entry->field_18 = 0;
        entry->field_1c = 0;
        entry->field_28 = &entry->field_18;
        entry->field_2c = &entry->field_1c;
        entry->field_20 = &entry->field_44;
        entry->field_24 = &entry->field_48;
        entry->field_30 = 0;
        entry->field_34 = 0;
        entry->field_38 = 0;
        entry->field_3c = 0;
        entry->field_40 = 0;
        entry->field_44 = 0;
        entry->field_48 = 0;
        entry->field_50 = 0;
        entry->field_14 = -1;
        entry->variant = (u8)variant;
        entry->field_54 = 0;
        entry->field_58 = 0;
        return entry;
    }
    return 0;
}
