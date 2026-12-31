#include "hexplore_types.h"

extern char DAT_004400ac[];
extern s32 FUN_004304f0(s32 first, s32 second, s32 third);
extern void FUN_00416a20(s32 code, const char *message);

// @hexplore 0x00406f80
// src: EXE 0x00406f80
s32 FUN_00406f80(s32 first, s32 second, s32 third)
{
    if (FUN_004304f0(first, second, third) == -1) {
        FUN_00416a20(2, DAT_004400ac);
    }
    return 1;
}
