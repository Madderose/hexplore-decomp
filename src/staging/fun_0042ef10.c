#include "hexplore_types.h"

extern u8 DAT_004e6588[257];
extern s32 DAT_004e668c;
extern s32 DAT_004e6690;
extern s32 DAT_004e6698[3];

void* __cdecl memset(void* dest, s32 value, u32 count);
#pragma intrinsic(memset)

// @hexplore 0x0042ef10
// src: CRT_LIB mbctype.obj::_setSBCS
void crt_set_sbcs(void)
{
    memset(DAT_004e6588, 0, sizeof(DAT_004e6588));
    DAT_004e668c = 0;
    DAT_004e6690 = 0;
    memset(DAT_004e6698, 0, sizeof(DAT_004e6698));
}
