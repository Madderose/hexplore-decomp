#include "hexplore_types.h"

extern s32 DAT_00440150;
extern s32 FUN_004157d0(s32 first, s32 second);

// @hexplore 0x0040b7e0
// src: EXE 0x0040b7e0
void FUN_0040b7e0(void)
{
    DAT_00440150 = FUN_004157d0(0x3570, 0x8001);
}
