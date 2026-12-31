#include "hexplore_types.h"

extern s32 DAT_0044cfe8[1024];
extern s32 DAT_0044dfe8;

// @hexplore 0x00415d50
// src: EXE 0x00415d50
s32 FUN_00415d50(s32 limit)
{
    s32 result = 0;
    if (limit > 0) {
        s32 value = DAT_0044cfe8[DAT_0044dfe8++];
        DAT_0044dfe8 &= 0x3ff;
        result = value % (limit + 1);
    }
    return result;
}
