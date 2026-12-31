#include "hexplore_types.h"

extern s32 DAT_004e6198;

// @hexplore 0x0042b830
// src: EXE 0x0042b830
s32 FUN_0042b830(void)
{
    DAT_004e6198 = DAT_004e6198 * 214013 + 2531011;
    return (DAT_004e6198 >> 16) & 0x7fff;
}
