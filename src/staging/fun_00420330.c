#include "hexplore_types.h"

extern u8 DAT_004ebaa0[64 * 64];

// @hexplore 0x00420330
// src: EXE 0x00420330
void FUN_00420330(u32 step)
{
    u32 row_acc;
    s32 col_acc;
    u8* dst;
    s32 inner_step;
    s32 row;
    s32 col;

    step &= 0xFFFFu;
    row_acc = 0;
    dst = DAT_004ebaa0;
    inner_step = 0xFFFF - (s32)step;

    for (row = 0; row < 64; row++) {
        col_acc = (s32)(row_acc & 0xFFFF0000u);
        for (col = 0; col < 64; col++) {
            col_acc += inner_step;
            *dst++ = (u8)(col_acc >> 16);
        }
        row_acc += step;
    }
}
