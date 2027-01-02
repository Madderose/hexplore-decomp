#include "hexplore_types.h"

extern s32 FUN_0042fb10(u32 *words, s32 bit_position);
extern s32 FUN_0042fb80(u32 *words, s32 bit_position);

// @hexplore 0x0042fbf0
// src: CRT_LIB intrncvt.obj::__RoundMan
s32 crt_round_man(u32 *words, s32 precision)
{
    s32 index;
    s32 bit;
    s32 position;
    s32 last;
    u32 *word;
    s32 carry = 0;

    last = precision - 1;
    position = last + 1;
    index = position / 32;
    bit = 31 - position % 32;
    word = &words[index];
    if ((*word & (1 << bit)) && !FUN_0042fb10(words, position + 1)) {
        carry = FUN_0042fb80(words, last);
    }
    *word &= 0xffffffff << bit;
    for (index++; index < 3; index++) {
        words[index] = 0;
    }
    return carry;
}
