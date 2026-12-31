#include "hexplore_types.h"

extern s32 DAT_004400d8;
extern void FUN_00421d40(s32 arg);
extern void FUN_00415900(s32 arg);

// @hexplore 0x0040a550
// src: EXE 0x0040a550
void FUN_0040a550(s32 arg)
{
    FUN_00421d40(arg);
    FUN_00415900(DAT_004400d8);
}
