#include "hexplore_types.h"

// @sym __imp__ShowCursor@4 0x00595378
__declspec(dllimport) s32 __stdcall ShowCursor(BOOL show);

// @hexplore 0x004169e0
// src: EXE 0x004169e0
s32 platform_show_cursor(BOOL show)
{
    return ShowCursor(show);
}
