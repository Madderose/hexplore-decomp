#include "hexplore_types.h"

extern s32 FUN_0042e330(s32 first, s32 second, s32 third);
extern void FUN_00416a20(s32 code, const char* text);
extern char DAT_004400ac[];

// @hexplore 0x00406fc0
// src: EXE 0x00406fc0
s32 FUN_00406fc0(s32 first, s32 second, s32 third)
{
    if (FUN_0042e330(first, second, third) == -1) {
        FUN_00416a20(4, DAT_004400ac);
    }
    return 1;
}
