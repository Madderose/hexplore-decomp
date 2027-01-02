#include "hexplore_types.h"

// @hexplore 0x0042fb10
// src: CRT_LIB intrncvt.obj::__ZeroTail
s32 crt_zero_tail(const u32 *words, s32 bit_pos)
{
    s32 word_idx = bit_pos / 32;
    u32 mask = ~((u32)-1 << (31 - (bit_pos % 32)));

    if ((words[word_idx] & mask) != 0) {
        return 0;
    }

    for (word_idx++; word_idx < 3; word_idx++) {
        if (words[word_idx] != 0) {
            return 0;
        }
    }

    return 1;
}
