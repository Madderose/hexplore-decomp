#include "hexplore_types.h"

extern s32 FUN_0042e030(s32 value);

// @hexplore 0x00407000
// src: EXE 0x00407000
s32 FUN_00407000(s32 value)
{
    return FUN_0042e030(value) != -1;
}
