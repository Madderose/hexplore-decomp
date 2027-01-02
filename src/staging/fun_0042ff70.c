#include "hexplore_types.h"

extern u8 DAT_004e68c8[];
extern void FUN_0042fda0(void* arg0, void* arg1, void* arg2);

// @hexplore 0x0042ff70
// src: CRT_LIB intrncvt.obj::__ld12tod
void crt_ld12tod(void* arg0, void* arg1)
{
    FUN_0042fda0(arg0, arg1, &DAT_004e68c8);
}
