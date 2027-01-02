#include "hexplore_types.h"

// @sym __imp__RegSetValueExA@24 0x005953d4
__declspec(dllimport) s32 __stdcall RegSetValueExA(
    HANDLE key,
    LPCSTR value_name,
    DWORD reserved,
    DWORD type,
    const BYTE* data,
    DWORD data_size
);

// @hexplore 0x00405d70
// src: EXE 0x00405d70
BOOL registry_set_dword(HANDLE key, LPCSTR value_name, DWORD value)
{
    return RegSetValueExA(key, value_name, 0, 4, (const BYTE*)&value, 4) == 0;
}
