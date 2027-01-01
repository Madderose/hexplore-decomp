#include "hexplore_types.h"

typedef struct Fun00401930Point {
    u8 x;
    u8 y;
} Fun00401930Point;

typedef struct Fun00401930Object {
    u32 flags;
    u32 flags_04;
    u8 unknown_08[0x08];
    s32 field_10;
    u8 unknown_14[0x40];
    s32 field_54;
    u8 unknown_58[0x24];
    s32 field_7c;
    s32 field_80;
    u32 flags_84;
    s32 field_88;
    s32 field_8c;
    u8 unknown_90[0x04];
    s32 field_94;
    s32 field_98;
    s32 field_9c;
    s32 field_a0;
    s32 field_a4;
    s32 field_a8;
    s32 field_ac;
    s32 field_b0;
    u8 unknown_b4[0x04];
    s32 field_b8;
    s32 field_bc;
    s32 field_c0;
    u8 unknown_c4[0x34];
    Fun00401930Point points[0x22];
    s32 field_13c;
    s32 field_140;
} Fun00401930Object;

extern s32 FUN_00416d70(void);
extern s32 FUN_00416d50(void);

// @hexplore 0x00401930
// src: EXE 0x00401930
void FUN_00401930(Fun00401930Object *object)
{
    object->points[object->field_bc + 1].x = (u8)object->field_13c;
    object->points[object->field_bc + 1].y = (u8)object->field_140;
    object->field_b8 = object->field_bc + 1;
    if (object->field_c0 + object->field_10 <= FUN_00416d70() || (object->flags & 8)) {
        object->flags &= ~0xc;
        object->flags_84 |= 1;
        object->flags |= 2;
        object->field_80 = 0;
        object->field_88 = object->field_13c * 16 + 8;
        object->field_8c = object->field_140 * 16 + 8;
        object->field_ac = object->field_88;
        object->field_b0 = object->field_8c;
        object->field_98 = 0;
        object->field_9c = 0;
        object->field_a0 = 0;
        object->field_a4 = 0;
        object->field_7c = 1;
        object->field_a8 = FUN_00416d50();
        if (!(object->flags_04 & 1) && object->field_54 != 1) {
            object->field_94 = (object->field_94 + 0x100) & 0x600;
        }
    }
}
