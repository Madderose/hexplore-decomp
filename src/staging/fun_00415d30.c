#include "hexplore_types.h"

extern s32 DAT_0044cfe8[1024];
extern s32 FUN_0042b830(void);

// @hexplore 0x00415d30
// src: EXE 0x00415d30
void FUN_00415d30(void)
{
    s32 i;
    s32* dst = DAT_0044cfe8;

    for (i = 1024; i != 0; i--) {
        *dst++ = FUN_0042b830();
    }
}
