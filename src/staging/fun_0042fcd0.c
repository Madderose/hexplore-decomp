#include "hexplore_types.h"

// @hexplore 0x0042fcd0
// src: EXE 0x0042fcd0
s32 FUN_0042fcd0(const s32* values)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        if (values[i] != 0) {
            return 0;
        }
    }
    return 1;
}
