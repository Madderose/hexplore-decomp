#include "hexplore_types.h"

// @sym __imp__OemToCharA@8 0x00595370
__declspec(dllimport) BOOL __stdcall OemToCharA(LPCSTR src, LPSTR dst);

// @hexplore 0x00416e10
// src: EXE 0x00416e10
BOOL platform_oem_to_char(LPCSTR src, LPSTR dst)
{
    return OemToCharA(src, dst);
}
