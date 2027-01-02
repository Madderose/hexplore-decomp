#include "hexplore_types.h"

extern u8 DAT_004e6589[];
extern u16 DAT_004e6372[];

// @hexplore 0x0042f100
// src: CRT_LIB ismbbyte.obj::_x_ismbbtype
s32 crt_x_ismbbtype(u8 ch, u32 ctype_mask, u32 mb_mask)
{
    if ((DAT_004e6589[ch] & mb_mask) || (ctype_mask ? (DAT_004e6372[ch] & ctype_mask) : 0)) {
        return 1;
    }
    return 0;
}
