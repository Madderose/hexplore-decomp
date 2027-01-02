#include "hexplore_types.h"

extern s32 DAT_004e6574;
extern u16* DAT_004e6368;
extern s32 FUN_0042ea40(s32 ch, s32 mask);

// @hexplore 0x00430340
// src: CRT_LIB _ctype.obj::_isspace
s32 crt_isspace(s32 ch)
{
    if (DAT_004e6574 > 1) {
        return FUN_0042ea40(ch, 8);
    }
    return DAT_004e6368[ch] & 8;
}
