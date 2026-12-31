#include "hexplore_types.h"

extern u32 DAT_0044e168;
extern DWORD DAT_0044e164;
extern DWORD DAT_0044e16c;

// @sym __imp__GetTickCount@0 0x0059527c
__declspec(dllimport) DWORD __stdcall GetTickCount(void);

// @hexplore 0x00416b80
// src: EXE 0x00416b80
DWORD FUN_00416b80(void)
{
    if (DAT_0044e168 == 1) {
        return DAT_0044e164 - DAT_0044e16c;
    }
    return GetTickCount() - DAT_0044e16c;
}
