#include "hexplore_types.h"

extern s32 DAT_0044cde0[128];
extern s32 DAT_0044cfe0;

// @hexplore 0x00415d00
// src: EXE 0x00415d00
s32 FUN_00415d00(s32 limit)
{
    s32 result = 0;
    if (limit > 0) {
        s32 value = DAT_0044cde0[DAT_0044cfe0++];
        DAT_0044cfe0 &= 0x7f;
        result = value % (limit + 1);
    }
    return result;
}
