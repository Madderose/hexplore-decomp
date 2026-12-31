#include "hexplore_types.h"

extern s32 DAT_0044cddc;

// @hexplore 0x00415c00
// src: EXE 0x00415c00
s32 FUN_00415c00(void)
{
    if (DAT_0044cddc != 0) {
        DAT_0044cddc = 0;
        return 1;
    }
    return 0;
}
