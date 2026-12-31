#include "hexplore_types.h"

extern s32 FUN_00432360(s32 value);

// @hexplore 0x00406f60
// src: EXE 0x00406f60
s32 FUN_00406f60(s32 value)
{
    s32 result = FUN_00432360(value);

    if (result == -1) {
        result = 0;
    }
    return result;
}
