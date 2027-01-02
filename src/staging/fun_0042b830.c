#include "hexplore_types.h"

extern s32 DAT_004e6198;

// @hexplore 0x0042b830
// src: CRT_LIB rand.obj::_rand
s32 crt_rand(void)
{
    DAT_004e6198 = DAT_004e6198 * 214013 + 2531011;
    return (DAT_004e6198 >> 16) & 0x7fff;
}
