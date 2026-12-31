#include "hexplore_types.h"

extern s32 FUN_00415d50(s32 value);

// @hexplore 0x004040d0
// src: EXE 0x004040d0
s32 FUN_004040d0(void)
{
    return FUN_00415d50(0x78) + 0xa;
}
