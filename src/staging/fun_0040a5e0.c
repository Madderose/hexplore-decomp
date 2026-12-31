#include "hexplore_types.h"

extern s32 DAT_004400dc;
extern void FUN_00421d40(s32 arg0);
extern void FUN_00415900(s32 arg0);

// @hexplore 0x0040a5e0
// src: EXE 0x0040a5e0
void FUN_0040a5e0(s32 arg0)
{
    FUN_00421d40(arg0);
    FUN_00415900(DAT_004400dc);
}
