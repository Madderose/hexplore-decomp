#include "hexplore_types.h"

extern s32 DAT_004ea330[32];

// @hexplore 0x00415bb0
// src: EXE 0x00415bb0
s32 FUN_00415bb0(s32 value, u32 index)
{
    if (index < 32) {
        DAT_004ea330[index] = value;
        return 1;
    }
    return 0;
}
