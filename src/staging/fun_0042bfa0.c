#include "hexplore_types.h"

extern u32 FUN_0042f8b0(u32 new_value, u32 mask);

// @hexplore 0x0042bfa0
// src: CRT_LIB fp8.obj::__setdefaultprecision
void crt_setdefaultprecision(void)
{
    FUN_0042f8b0(0x10000, 0x30000);
}
