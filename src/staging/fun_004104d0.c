#include "hexplore_types.h"
#include <stdlib.h>

extern u8 *DAT_004e9714;
extern s32 DAT_004e971c;

// @hexplore 0x004104d0
// src: EXE 0x004104d0
s32 FUN_004104d0(u8 start_x, u8 start_y, u8 end_x, u8 end_y, u8 from_x, u8 from_y,
                 u8 *out_x, u8 *out_y, u8 mask)
{
    s32 step_x = 1;
    s32 stride = DAT_004e971c;
    s32 x;
    s32 y;
    u8 *cell;
    s32 step_y;
    s32 origin_x;
    s32 origin_y;
    s32 rise;
    s32 span_y;
    s32 span_x;
    s32 error;

    y = from_y;
    x = from_x;
    cell = DAT_004e9714 + stride * y + x;
    if (end_x < start_x) {
        step_x = -1;
    }
    origin_y = start_y;
    rise = end_y - origin_y;
    step_y = 1;
    origin_x = start_x;
    span_x = abs(end_x - origin_x);
    span_y = abs(rise);
    if (rise < 0) {
        step_y = -1;
        stride = -DAT_004e971c;
    }
    if (span_x >= span_y) {
        error = abs(x - origin_x) * span_y;
        error = (error + span_x / 2) % span_x;
        while (origin_x != x && (*cell & mask)) {
            error -= span_y;
            if (error <= 0) {
                y -= step_y;
                cell -= stride;
                error += span_x;
            }
            x -= step_x;
            cell -= step_x;
        }
    } else {
        error = abs(y - origin_y) * span_x;
        error = (error + span_y / 2) % span_y;
        while (origin_y != y && (*cell & mask)) {
            error -= span_x;
            if (error <= 0) {
                x -= step_x;
                cell -= step_x;
                error += span_y;
            }
            y -= step_y;
            cell -= stride;
        }
    }
    *out_x = (u8)x;
    *out_y = (u8)y;
    return 1;
}
