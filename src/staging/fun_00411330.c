#include "hexplore_types.h"

extern s32 DAT_0044ba88;
extern s32 DAT_0044ba8c;
extern void FUN_00420e60(s32 value);

// @hexplore 0x00411330
// src: EXE 0x00411330
void FUN_00411330(void)
{
    FUN_00420e60(DAT_0044ba88);
    FUN_00420e60(DAT_0044ba8c);
}
