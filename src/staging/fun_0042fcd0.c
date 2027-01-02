#include "hexplore_types.h"

// @hexplore 0x0042fcd0
// src: CRT_LIB intrncvt.obj::__IsZeroMan
s32 crt_is_zero_man(const s32* values)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        if (values[i] != 0) {
            return 0;
        }
    }
    return 1;
}
