#include "hexplore_types.h"

extern s32 DAT_004e5fb8;
extern s32 DAT_00574a18;
extern u8 DAT_00573a00[];
extern s32 DAT_00573a08;

extern void FUN_004160a0(s32 arg0, s32 code, s32* out_values);
extern void FUN_004164c0(u8* context, s32 first, s32 flag, s32 value,
                         s32 state, s32 limit);

// @hexplore 0x00412d50
// src: EXE 0x00412d50
void FUN_00412d50(s32 value)
{
    s32 values[3];

    if (DAT_004e5fb8 != 2) {
        FUN_004160a0(DAT_00574a18, 0x4c0, values);
        if (values[0] != 0) {
            FUN_004164c0(DAT_00573a00, values[0], 1, value, DAT_00573a08, 0x1e);
        }
    }
}
