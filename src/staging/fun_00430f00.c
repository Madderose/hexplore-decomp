#include "hexplore_types.h"

// @hexplore 0x00430f00
// src: EXE 0x00430f00
s32 FUN_00430f00(u32 a, u32 b, u32* out_sum)
{
    s32 overflow = 0;
    u32 sum = a + b;
    if (a > sum || b > sum) {
        overflow = 1;
    }
    *out_sum = sum;
    return overflow;
}
