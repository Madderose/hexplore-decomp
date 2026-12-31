#include "hexplore_types.h"

extern s32 DAT_0044c4e8;
extern void FUN_00422970(s32 value);

// @hexplore 0x00412bd0
// src: EXE 0x00412bd0
void FUN_00412bd0(void)
{
    if (DAT_0044c4e8 != -1) {
        FUN_00422970(DAT_0044c4e8);
    }
    DAT_0044c4e8 = -1;
}
