#include "hexplore_types.h"

extern s32 (*DAT_004eb604)(s32 arg);

// @hexplore 0x0042ebb0
// src: EXE 0x0042ebb0
s32 FUN_0042ebb0(s32 arg)
{
    if (DAT_004eb604 != 0 && DAT_004eb604(arg) != 0) {
        return 1;
    }
    return 0;
}
