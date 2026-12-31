#include "hexplore_types.h"

extern s32 DAT_004400e0;
extern s32 DAT_004400e4;
extern void FUN_00421c70(s32 value);

// @hexplore 0x0040a4c0
// src: EXE 0x0040a4c0
void FUN_0040a4c0(void)
{
    FUN_00421c70(DAT_004400e0);
    FUN_00421c70(DAT_004400e4);
}
