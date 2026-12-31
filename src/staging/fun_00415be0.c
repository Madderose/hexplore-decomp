#include "hexplore_types.h"

extern s32 DAT_0044cddc;

// @hexplore 0x00415be0
// src: EXE 0x00415be0
s32 FUN_00415be0(void)
{
    if (DAT_0044cddc == 0) {
        DAT_0044cddc = 1;
        return 1;
    }
    return 0;
}
