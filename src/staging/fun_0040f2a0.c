/* stdio.h is unused, but its presence changes MSVC 4.1 register allocation here. */
#include <stdio.h>
#include <stdlib.h>
#include "hexplore_types.h"

// @hexplore 0x0040f2a0
// src: EXE 0x0040f2a0
void FUN_0040f2a0(u8 x1, u8 y1, u8 x2, u8 y2, u8 point_x, u8 point_y, u8 *out_x, u8 *out_y)
{
    u32 delta_x = abs(x2 - x1);
    u32 delta_y = abs(y2 - y1);
    s32 x;
    s32 y;

    x = point_x;
    y = point_y;
    if (delta_y <= delta_x) {
        if (x1 <= x2) {
            x--;
        } else {
            x++;
        }
        if (y2 >= y1) {
            y = y1 + (abs(x - x1) * delta_y + (delta_x >> 1)) / delta_x;
        } else {
            y = y1 - (abs(x - x1) * delta_y + (delta_x >> 1)) / delta_x;
        }
    } else {
        if (y2 >= y1) {
            y--;
        } else {
            y++;
        }
        if (x1 <= x2) {
            x = x1 + (abs(y - y1) * delta_x + (delta_y >> 1)) / delta_y;
        } else {
            x = x1 - (abs(y - y1) * delta_x + (delta_y >> 1)) / delta_y;
        }
    }
    *out_x = x;
    *out_y = y;
}
