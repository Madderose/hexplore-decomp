#include "hexplore_types.h"

// @sym __imp__lstrlenA@4 0x00595328
__declspec(dllimport) s32 __stdcall lstrlenA(LPCSTR text);

// @sym __imp__RegSetValueExA@24 0x005953d4
__declspec(dllimport) s32 __stdcall RegSetValueExA(
    HANDLE key,
    LPCSTR value_name,
    DWORD reserved,
    DWORD type,
    const BYTE* data,
    DWORD data_size
);

// @hexplore 0x00405d40
// src: EXE 0x00405d40
BOOL registry_set_string(HANDLE key, LPCSTR value_name, LPCSTR text)
{
    return RegSetValueExA(key, value_name, 0, 1, (const BYTE*)text, lstrlenA(text)) == 0;
}
