#include "hexplore_types.h"

extern s32 FUN_00430f00(u32 a, u32 b, u32* out_sum);

/* Adds one unit at bit position `precision` of a big-endian-word mantissa. */
// @hexplore 0x0042fb80
// src: CRT_LIB intrncvt.obj::__IncMan
s32 crt_inc_man(u32* man, s32 precision)
{
    s32 index;
    u32 mask;
    s32 carry;

    mask = 1;
    index = precision / 32;
    mask <<= (char)(31 - (precision % 32));
    carry = FUN_00430f00(man[index], mask, &man[index]);
    for (--index; index >= 0 && carry; index--) {
        carry = FUN_00430f00(man[index], 1, &man[index]);
    }
    return carry;
}
