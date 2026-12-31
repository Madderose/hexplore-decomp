#include "hexplore_types.h"

// @sym __imp__GetTickCount@0 0x0059527c
__declspec(dllimport) u32 __stdcall GetTickCount(void);

extern u32 DAT_0044e16c;
extern s32 DAT_0044e170;
extern s32 DAT_0044e174;
extern s32 DAT_0044e178;
extern s32 DAT_0044e190;

// @hexplore 0x00416d90
// src: EXE 0x00416d90
void FUN_00416d90(s32 first_value, s32 second_value)
{
    u32 now = GetTickCount();

    DAT_0044e178 = first_value;
    DAT_0044e174 = second_value;
    DAT_0044e16c = now - second_value;
    DAT_0044e170 = second_value;
    DAT_0044e190 = 1;
}
