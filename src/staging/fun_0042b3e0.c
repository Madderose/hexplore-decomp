#include "hexplore_types.h"

extern s32 FUN_0042b400(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

// @hexplore 0x0042b3e0
// src: CRT_LIB open.obj::__open
s32 crt_open(s32 arg0, s32 arg1, s32 arg2)
{
    return FUN_0042b400(arg0, arg1, 64, arg2);
}
