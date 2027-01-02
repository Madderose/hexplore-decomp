#include "hexplore_types.h"

extern void FUN_00431db0(s32 arg);

// @hexplore 0x00431da0
// src: CRT_LIB fflush.obj::__flushall
void crt_flushall(void)
{
    FUN_00431db0(1);
}
