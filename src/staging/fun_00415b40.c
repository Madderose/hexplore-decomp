#include "hexplore_types.h"

extern u32 DAT_0044cdcc;
extern u32 DAT_0044cdd0;
extern s32 DAT_004ea2e0[10];

// @hexplore 0x00415b40
// src: EXE 0x00415b40
s32 FUN_00415b40(void)
{
    s32 value = 0;

    if (DAT_0044cdd0 != DAT_0044cdcc) {
        value = DAT_004ea2e0[DAT_0044cdd0];
        DAT_0044cdd0 = (DAT_0044cdd0 + 1) % 10;
    }
    return value;
}
