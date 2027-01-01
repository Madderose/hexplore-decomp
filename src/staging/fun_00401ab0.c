#include "hexplore_types.h"

typedef struct Fun00401ab0Object {
    u32 flags;
    u8 unknown_04[0x64];
    s32 field_68;
    u8 unknown_6c[0x04];
    u8 field_70[0x04];
    s32 field_74;
    u8 unknown_78[0x04];
    s32 field_7c;
    s32 field_80;
    u32 flags_84;
    u8 unknown_88[0x10];
    s32 field_98;
    s32 field_9c;
    s32 field_a0;
    s32 field_a4;
    s32 field_a8;
    u8 unknown_ac[0x90];
    s32 field_13c;
    s32 field_140;
} Fun00401ab0Object;

extern s32 DAT_004e5db4;
extern void FUN_0040a680(s32 context, s32 value, s32 kind, void *data,
                         s32 first, s32 second, s32 flags);
extern s32 FUN_00416d50(void);

// @hexplore 0x00401ab0
// src: EXE 0x00401ab0
void FUN_00401ab0(Fun00401ab0Object *object)
{
    if (object->field_68 != -1) {
        FUN_0040a680(object->field_74, DAT_004e5db4, object->field_68, object->field_70,
                     object->field_13c, object->field_140, 2);
    }
    if (object->field_7c != 2 && object->field_7c != 5 && object->field_7c != 3 &&
        (object->flags & 0x44) == 0 && (object->flags & 2) != 0) {
        object->field_7c = 3;
        object->flags_84 |= 1;
        object->field_80 = 0;
        object->field_98 = 0;
        object->field_9c = 0;
        object->field_a0 = 0;
        object->field_a4 = 0;
        object->field_a8 = FUN_00416d50();
    }
}
