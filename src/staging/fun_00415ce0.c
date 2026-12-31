#include "hexplore_types.h"

extern s32 DAT_0044cde0[128];
extern s32 FUN_0042b830(void);

// @hexplore 0x00415ce0
// src: EXE 0x00415ce0
void FUN_00415ce0(void)
{
    s32 *dst = DAT_0044cde0;
    s32 count = 128;

    do {
        *dst++ = FUN_0042b830();
    } while (--count != 0);
}
