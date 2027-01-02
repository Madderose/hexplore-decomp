#include "hexplore_types.h"

extern s32 FUN_0042f870(s32 first, u32 flags);

// @hexplore 0x0042f8b0
// src: CRT_LIB ieee87.obj::__controlfp
s32 crt_controlfp(s32 first, u32 flags)
{
    return FUN_0042f870(first, flags & 0xfff7ffff);
}
