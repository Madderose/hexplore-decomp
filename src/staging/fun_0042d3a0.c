#include "hexplore_types.h"

extern void FUN_00430460(s32 handle, s32 value);

// @hexplore 0x0042d3a0
// src: CRT_LIB input.obj::__un_inc
void crt_un_inc(s32 handle, s32 value)
{
    if (handle != -1) {
        FUN_00430460(handle, value);
    }
}
