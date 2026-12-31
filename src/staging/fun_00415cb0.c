#include "hexplore_types.h"

// @hexplore 0x00415cb0
// src: EXE 0x00415cb0
s32 FUN_00415cb0(s32 angle_a, s32 angle_b)
{
    s32 diff = angle_a - angle_b;
    if (diff < 0) {
        diff += 0x800;
    }
    if (diff > 0x400) {
        diff = 0x800 - diff;
    }
    return diff;
}
