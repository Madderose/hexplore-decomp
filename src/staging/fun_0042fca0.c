#include "hexplore_types.h"

// @hexplore 0x0042fca0
// src: EXE 0x0042fca0
void FUN_0042fca0(s32* dst, const s32* src)
{
    const s32* src_ptr = src;
    s32* dst_ptr = dst;
    s32 count;

    for (count = 3; count > 0; count--) {
        *dst_ptr++ = *src_ptr++;
    }
}
