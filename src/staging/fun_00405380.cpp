#include "hexplore_types.h"

extern "C" {

extern int abs(int value);
#pragma intrinsic(abs)

// @hexplore 0x00405380
// src: EXE 0x00405380
void FUN_00405380(s32 *x_position, s32 *y_position, s32 target_x, s32 target_y)
{
    s32 step_y = 1;
    s32 step_x = 1;
    s32 x = *x_position;

    if (target_x != x || *y_position != target_y) {
        s32 y = *y_position;
        s32 delta_x = target_x - x;
        s32 delta_y = target_y - y;

        if (target_x < x) {
            step_x = -1;
        }
        if (delta_y < 0) {
            step_y = -1;
        }
        delta_x = abs(delta_x);
        delta_y = abs(delta_y);
        if (delta_x >= delta_y) {
            y += (delta_x / 2 + delta_y) / delta_x * step_y;
            x += step_x;
        } else {
            x += (delta_y / 2 + delta_x) / delta_y * step_x;
            y += step_y;
        }
        *x_position = x;
        *y_position = y;
    }
}

}
