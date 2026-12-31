#include "hexplore_types.h"

extern u32 DAT_0044cdd4;
extern u32 DAT_0044cdd8;
extern s32 DAT_004ea308[10];

// @hexplore 0x00415b70
// src: EXE 0x00415b70
s32 FUN_00415b70(void)
{
    s32 value = 0;

    if (DAT_0044cdd8 != DAT_0044cdd4) {
        value = DAT_004ea308[DAT_0044cdd8];
        DAT_0044cdd8 = (DAT_0044cdd8 + 1) % 10;
    }
    return value;
}
