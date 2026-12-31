#include "hexplore_types.h"

// @hexplore 0x0040a600
// src: EXE 0x0040a600
extern "C" s32 FUN_0040a600(s32 first_x, s32 first_y, s32 second_x, s32 second_y)
{
    s32 distance;
    s32 delta_x = second_x - first_x;
    s32 delta_y = second_y - first_y;

    if (delta_x < 0) {
        delta_x = -delta_x;
    }
    if (delta_y < 0) {
        delta_y = -delta_y;
    }
    distance = (delta_x > delta_y) ? delta_x : delta_y;
    if (distance <= 30) {
        return distance * -100 / 30 + 100;
    }
    return -1;
}
