#include "hexplore_types.h"

// @hexplore 0x0042eeb0
// src: EXE 0x0042eeb0
s32 FUN_0042eeb0(s32 codepage)
{
    switch (codepage) {
    case 932:
        return 0x411;
    case 936:
        return 0x804;
    case 949:
        return 0x412;
    case 950:
        return 0x404;
    default:
        return 0;
    }
}
