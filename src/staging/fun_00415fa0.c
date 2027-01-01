#include <windows.h>
#include "hexplore_types.h"

extern s32 FUN_00415be0(void);

extern char *DAT_004ea3b0;
extern s32 DAT_004ea3b4;
extern s32 DAT_004ea3b8;
extern s32 DAT_004ea3bc;
extern s32 DAT_0044e0f0;

// @hexplore 0x00415fa0
// src: EXE 0x00415fa0
s32 FUN_00415fa0(char *buffer, s32 second, s32 third, s32 length)
{
    if (!FUN_00415be0()) {
        return 0;
    }
    DAT_004ea3b8 = third;
    DAT_004ea3b0 = buffer;
    DAT_004ea3bc = length;
    DAT_004ea3b0[DAT_004ea3bc] = '_';
    DAT_004ea3b0[DAT_004ea3bc + 1] = 0;
    DAT_004ea3b4 = second;
    DAT_0044e0f0 = 1;
    return 1;
}
