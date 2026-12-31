#include "hexplore_types.h"
#include <string.h>

/* CRT float-to-integer helper emitted for the (s32) cast. */
// @sym __ftol 0x0042af6c

extern u8 DAT_004ecda0[0x300];
extern u8 DAT_004ecaa0[0x300];
extern const f32 DAT_0043e0e0;

// @hexplore 0x00420d40
// src: EXE 0x00420d40
void FUN_00420d40(s32 amount)
{
    f32 factor;
    s32 i;
    u8* src;
    u8* dst;

    if (amount == 0) {
        memcpy(DAT_004ecaa0, DAT_004ecda0, 0x300);
        return;
    }

    factor = (f32)amount * DAT_0043e0e0;
    src = DAT_004ecda0;
    dst = DAT_004ecaa0;
    for (i = 0; i < 0x300; i++) {
        s32 base = *src;
        s32 value = base + (s32)((0xff - base) * factor);
        if (value > 0xff) {
            value = 0xff;
        }
        *dst = (u8)value;
        src++;
        dst++;
    }
}
