#include "hexplore_types.h"

extern s32 FUN_0042e100(s32 first, s32 second, s32 third);

// @hexplore 0x004070d0
// src: EXE 0x004070d0
s32 file_seek(s32 first, s32 second, s32 third)
{
    return FUN_0042e100(first, second, third);
}
