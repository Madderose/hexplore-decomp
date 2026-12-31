#include "hexplore_types.h"

extern u32 DAT_0044e19c;
extern DWORD DAT_0044e16c;

// @sym __imp__GetTickCount@0 0x0059527c
__declspec(dllimport) DWORD __stdcall GetTickCount(void);

// @hexplore 0x00416b20
// src: EXE 0x00416b20
void FUN_00416b20(void)
{
    DAT_0044e19c = 1;
    DAT_0044e16c = GetTickCount();
}
