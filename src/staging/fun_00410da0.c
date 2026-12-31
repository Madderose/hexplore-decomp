#include <math.h>
#include "hexplore_types.h"

// @sym __ftol 0x0042af6c
extern u16 DAT_00449118[];

// @hexplore 0x00410da0
// src: EXE 0x00410da0
u16 FUN_00410da0(u8 from_x, u8 from_y, u8 to_x, u8 to_y)
{
    s32 delta_x = to_x - from_x;
    s32 delta_y = to_y - from_y;

    if (delta_x < 0) {
        delta_x = -delta_x;
    }
    if (delta_y < 0) {
        delta_y = -delta_y;
    }
    if (delta_x < 64 && delta_y < 64) {
        return DAT_00449118[delta_x * 64 + delta_y];
    }
    return (u16)(sqrt(delta_x * delta_x + delta_y * delta_y) * 256.0);
}
