#include "hexplore_types.h"

typedef struct Fun00401d80Object {
    u8 unknown_00[0x7c];
    s32 field_7c;
    s32 field_80;
    u32 flags_84;
    u8 unknown_88[0x10];
    s32 field_98;
    s32 field_9c;
    s32 field_a0;
    s32 field_a4;
    s32 field_a8;
} Fun00401d80Object;

extern s32 FUN_00416d50(void);

// @hexplore 0x00401d80
// src: EXE 0x00401d80
void FUN_00401d80(Fun00401d80Object* object)
{
    object->field_7c = 6;
    object->flags_84 |= 1;
    object->field_80 = 0;
    object->field_98 = 0;
    object->field_9c = 0;
    object->field_a0 = 0;
    object->field_a4 = 0;
    object->field_a8 = FUN_00416d50();
}
