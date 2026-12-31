#include "hexplore_types.h"

extern s32 FUN_00421da0(s32 first, s32 second, s32 third);

// @hexplore 0x004227b0
// src: EXE 0x004227b0
s32 FUN_004227b0(s32 first, s32 second)
{
    return FUN_00421da0(first, second, 100);
}
