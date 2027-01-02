#include "hexplore_types.h"

extern void FUN_0042b1c0(s32 code, s32 quick, s32 return_to_caller);

// @hexplore 0x0042b1a0
// src: CRT_LIB crt0dat.obj::__exit
void crt_quick_exit(s32 code)
{
    FUN_0042b1c0(code, 1, 0);
}
