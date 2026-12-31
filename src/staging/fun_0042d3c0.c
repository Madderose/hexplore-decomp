#include "hexplore_types.h"

extern s32 FUN_0042d370(s32 value);
extern s32 FUN_00430340(s32 result);

// @hexplore 0x0042d3c0
// src: EXE 0x0042d3c0
s32 FUN_0042d3c0(s32* counter, s32 value)
{
    s32 result;

    do {
        (*counter)++;
        result = FUN_0042d370(value);
    } while (FUN_00430340(result) != 0);

    return result;
}
