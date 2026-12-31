#include "hexplore_types.h"

extern void FUN_00430460(s32 handle, s32 value);

// @hexplore 0x0042d3a0
// src: EXE 0x0042d3a0
void FUN_0042d3a0(s32 handle, s32 value)
{
    if (handle != -1) {
        FUN_00430460(handle, value);
    }
}
