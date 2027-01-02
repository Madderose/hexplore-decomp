#include "hexplore_types.h"

// @hexplore 0x0042fcc0
// src: CRT_LIB intrncvt.obj::__FillZeroMan
void crt_fill_zero_man(s32* values)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        values[i] = 0;
    }
}
