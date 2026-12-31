#include "hexplore_types.h"

extern u8 DAT_00575a70[256];
extern s32 FUN_0042b830(void);

// @hexplore 0x0040c810
// src: EXE 0x0040c810
void FUN_0040c810(void)
{
    u8* dst = DAT_00575a70;
    s32 count = 256;

    do {
        *dst++ = (u8)FUN_0042b830();
        count--;
    } while (count != 0);
}
