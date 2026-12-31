#include "hexplore_types.h"

struct Fun00419a20State {
    u32 flags;
    u8 reserved_04[0x2b4];
    s32 field_2b8;
    s32 field_2bc;
    s32 field_2c0;
    s32 field_2c4;
};

extern s32 FUN_00416d70(void);

// @hexplore 0x00419a20
// src: EXE 0x00419a20
void FUN_00419a20(struct Fun00419a20State* state, s32 code, s32 arg1, s32 arg2)
{
    if (((state->flags & 0x1000) == 0 || code == 0x19 || code == 0x0d || code == 0x0e) &&
        (state->flags & 0x10) == 0) {
        state->field_2b8 = code;
        state->field_2bc = arg1;
        state->field_2c0 = arg2;
        state->field_2c4 = FUN_00416d70();
    }
}
