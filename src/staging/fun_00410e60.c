#include "hexplore_types.h"

extern u32 DAT_0044b120[0x258];
extern u32 DAT_0044ba80;

void* __cdecl memset(void* dest, s32 value, u32 count);
#pragma intrinsic(memset)

// @hexplore 0x00410e60
// src: EXE 0x00410e60
void FUN_00410e60(void)
{
    memset(DAT_0044b120, 0, sizeof(DAT_0044b120));
    DAT_0044ba80 = 0;
}
