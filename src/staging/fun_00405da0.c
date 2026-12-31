#include "hexplore_types.h"

// @sym __imp__RegCloseKey@4 0x005953d0
__declspec(dllimport) s32 __stdcall RegCloseKey(HANDLE key);

// @hexplore 0x00405da0
// src: EXE 0x00405da0
BOOL FUN_00405da0(HANDLE key)
{
    return RegCloseKey(key) == 0;
}
