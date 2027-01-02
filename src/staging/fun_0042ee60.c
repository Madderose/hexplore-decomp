#include "hexplore_types.h"

// @sym __imp__GetOEMCP@0 0x0059529c
__declspec(dllimport) u32 __stdcall GetOEMCP(void);

// @sym __imp__GetACP@0 0x005952a8
__declspec(dllimport) u32 __stdcall GetACP(void);

extern s32 DAT_004e66a4;
extern u32 DAT_004e6bb0;

// @hexplore 0x0042ee60
// src: CRT_LIB mbctype.obj::_getSystemCP
u32 crt_get_system_cp(s32 codepage)
{
    DAT_004e66a4 = 0;

    if (codepage == -2) {
        DAT_004e66a4 = 1;
        return GetOEMCP();
    }
    if (codepage == -3) {
        DAT_004e66a4 = 1;
        return GetACP();
    }
    if (codepage == -4) {
        DAT_004e66a4 = 1;
        return DAT_004e6bb0;
    }

    return (u32)codepage;
}
