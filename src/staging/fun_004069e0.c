#include "hexplore_types.h"

extern void* DAT_00440078;
extern u32 DAT_0044007c;

// @sym __imp__SmackClose@4 0x005953f4
__declspec(dllimport) void __stdcall SmackClose(void* smack);

// @hexplore 0x004069e0
// src: EXE 0x004069e0
u32 smack_close_video(void)
{
    u32 result = DAT_0044007c;

    if (result != 0) {
        SmackClose(DAT_00440078);
        DAT_0044007c = 0;
        result = 1;
    }
    return result;
}
