#include "hexplore_types.h"

extern s32 DAT_00440150;
extern void FUN_00415900(s32 value);

// @hexplore 0x0040b800
// src: EXE 0x0040b800
void FUN_0040b800(void)
{
    FUN_00415900(DAT_00440150);
}
