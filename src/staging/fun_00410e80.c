#include "hexplore_types.h"

extern u32 DAT_0044b120[0x258];
extern void* DAT_0044b118;
extern u32 DAT_0044ba80;
extern void FUN_004117b0(void* object);

void* __cdecl memset(void* dest, s32 value, u32 count);
#pragma intrinsic(memset)

// @hexplore 0x00410e80
// src: EXE 0x00410e80
void FUN_00410e80(void)
{
    memset(DAT_0044b120, 0, sizeof(DAT_0044b120));
    FUN_004117b0(DAT_0044b118);
    DAT_0044ba80 = 0;
}
