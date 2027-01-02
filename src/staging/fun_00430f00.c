#include "hexplore_types.h"

// @hexplore 0x00430f00
// src: CRT_LIB mantold.obj::___addl
s32 crt_addl(u32 a, u32 b, u32* out_sum)
{
    s32 overflow = 0;
    u32 sum = a + b;
    if (a > sum || b > sum) {
        overflow = 1;
    }
    *out_sum = sum;
    return overflow;
}
