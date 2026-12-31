#include "hexplore_types.h"

extern u8 DAT_004e61d0;
extern void FUN_0042c2a0(s32 first, s32 second, s32 third, s32 fourth);

// @hexplore 0x0042c590
// src: EXE 0x0042c590
void FUN_0042c590(s32 first, s32 second, s32 third, s32 fourth)
{
    DAT_004e61d0 = 1;
    FUN_0042c2a0(first, second, third, fourth);
    DAT_004e61d0 = 0;
}
