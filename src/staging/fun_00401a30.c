#include "hexplore_types.h"

typedef struct Fun00401a30Object {
    u8 unknown_00[0x40];
    s32 record_index;
    u8 unknown_44[0x38];
    s32 field_7c;
    s32 field_80;
    u32 flags_84;
    u8 unknown_88[0x0c];
    s32 field_94;
    s32 field_98;
    s32 field_9c;
    s32 field_a0;
    s32 field_a4;
    s32 field_a8;
} Fun00401a30Object;

typedef struct Fun00401a30Record {
    s32 type_index;
    u8 unknown_04[0x38];
} Fun00401a30Record;

typedef struct Fun00401a30TypeInfo {
    u32 flags;
    u8 unknown_04[0x5c];
} Fun00401a30TypeInfo;

extern Fun00401a30Record DAT_004d7104[];
extern Fun00401a30TypeInfo DAT_004401a8[];
extern s32 FUN_00416d50(void);

// @hexplore 0x00401a30
// src: EXE 0x00401a30
void FUN_00401a30(Fun00401a30Object *object, s32 value)
{
    if (DAT_004401a8[DAT_004d7104[object->record_index].type_index].flags & 0x20) {
        object->field_7c = 5;
    } else {
        object->field_7c = 2;
    }
    object->flags_84 |= 1;
    object->field_80 = 0;
    object->field_98 = 0;
    object->field_9c = 0;
    object->field_a0 = 0;
    object->field_a4 = 0;
    object->field_a8 = FUN_00416d50();
    object->field_94 = value;
}
