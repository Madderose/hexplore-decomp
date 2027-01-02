#include "hexplore_types.h"

// @hexplore 0x0042eeb0
// src: CRT_LIB mbctype.obj::_CPtoLCID
s32 crt_cp_to_lcid(s32 codepage)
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
