#include "hexplore_types.h"

extern s32 FUN_0042f100(u8 ch, u32 ctype_mask, u32 mb_mask);

// @hexplore 0x0042f0e0
// src: CRT_LIB ismbbyte.obj::__ismbblead
s32 crt_ismbblead(u8 ch)
{
    return FUN_0042f100(ch, 0, 4);
}
