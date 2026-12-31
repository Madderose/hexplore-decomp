#include "hexplore_types.h"

extern u32 DAT_004e6098;
extern s32 FUN_004227b0(s32 first, s32 second);

// @hexplore 0x0040a650
// src: EXE 0x0040a650
s32 FUN_0040a650(s32 first, s32 second)
{
    if (!(DAT_004e6098 & 4)) {
        return FUN_004227b0(first, second);
    }
    return -1;
}
