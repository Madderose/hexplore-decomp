#include "hexplore_types.h"

extern s32 DAT_004e6198;

// @hexplore 0x0042b820
// src: CRT_LIB rand.obj::_srand
void crt_srand(s32 value)
{
    DAT_004e6198 = value;
}
