#include "hexplore_types.h"

struct Fun00402f90Obj {
    u8 reserved_00[0x54];
    s32 state;
    u32 timestamp;
    u8 reserved_5c[0x04];
    s32 field_60;
    s32 field_64;
    u8 reserved_68[0x08];
    s32 field_70;
    s32 field_74;
    u8 reserved_78[0xc4];
    s32 field_13c;
    s32 field_140;
};

extern "C" {

extern s32 DAT_004e5db4;

extern s32 FUN_00403000(struct Fun00402f90Obj *obj, s32 arg);
extern void FUN_0040a680(s32 field_74, s32 global_val, s32 field_64, s32 *field_70,
                         s32 field_13c, s32 field_140, s32 mode);
extern u32 FUN_00416d70(void);

// @hexplore 0x00402f90
// src: EXE 0x00402f90
s32 FUN_00402f90(struct Fun00402f90Obj *obj, s32 arg)
{
    s32 result = FUN_00403000(obj, arg);

    if (result != -1) {
        if (obj->field_64 != -1 && obj->field_60 == -1) {
            FUN_0040a680(obj->field_74, DAT_004e5db4, obj->field_64,
                         &obj->field_70, obj->field_13c, obj->field_140, 2);
        }
        obj->state = 1;
        obj->field_60 = result;
        obj->timestamp = FUN_00416d70();
    }
    return result;
}

}
