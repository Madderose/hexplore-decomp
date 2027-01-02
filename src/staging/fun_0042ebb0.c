#include "hexplore_types.h"

extern s32 (*DAT_004eb604)(s32 arg);

// @hexplore 0x0042ebb0
// src: CRT_LIB handler.obj::__callnewh
s32 crt_callnewh(s32 arg)
{
    if (DAT_004eb604 != 0 && DAT_004eb604(arg) != 0) {
        return 1;
    }
    return 0;
}
