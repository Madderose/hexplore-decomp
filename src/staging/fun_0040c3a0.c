/* Header set and declaration order affect compiler register allocation. */
#include <stdio.h>
#include "hexplore_types.h"

extern s32 DAT_00440188;
extern s32 DAT_0044018c;
extern s32 DAT_00440190;
extern s32 DAT_00440194;
extern s32 DAT_00440198;
extern u8 DAT_004c5d70[];

extern void FUN_00420380(s32 level);
extern void FUN_004093c0(u8 *target, s32 x, s32 y, s32 width, s32 height, s32 color);

// @hexplore 0x0040c3a0
// src: EXE 0x0040c3a0
void FUN_0040c3a0(u8 *target, u8 *source, s32 level)
{
    s32 column;
    s32 row;
    s32 x_pos;
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    s32 left;
    s32 top;
    s32 x_step;
    s32 y_step;
    s32 x_start;
    s32 y_pos;
    s32 skip;
    u8 *dest;
    u8 *line;

    FUN_00420380(level);
    if (level < 0x7fff) {
        level *= 2;
    } else {
        level = 0xffff;
    }

    x = (((DAT_00440190 - DAT_00440188) * level) >> 16) + DAT_00440188;
    y = (((DAT_00440194 - DAT_0044018c) * level) >> 16) + DAT_0044018c;

    if (DAT_00440198 == 0) {
        width = 640 - ((level * 560) >> 16);
        height = 300 - ((level * 262) >> 16);
        x_step = 0x2800000 / width;
        y_step = 0x12c0000 / height;
        left = x - (width >> 1);
        top = y - (height >> 1);
    } else {
        width = ((level * 4480) >> 16) + 640;
        height = ((level * 2100) >> 16) + 300;
        x_step = 0x2800000 / width;
        y_step = 0x12c0000 / height;
        left = x - width * DAT_00440188 / 640;
        top = y - height * DAT_0044018c / 300 + 90;
    }

    x_pos = 0;
    y_pos = 0;
    if (left < 0) {
        x_pos = -(x_step * left);
        width += left;
        left = 0;
    }
    if (top < 90) {
        y_pos = (90 - top) * y_step;
        height += top - 90;
        top = 90;
    }
    if (left + width > 639) {
        width = 639 - left;
    }
    if (top + height > 389) {
        height = 389 - top;
    }

    x_start = x_pos;
    dest = &target[top * 640 + left];
    skip = 640 - width;
    line = source + (y_pos >> 16) * 640;

    for (row = 0; row < height; row++) {
        for (column = 0; column < width; column++) {
            *dest = DAT_004c5d70[(line[x_pos >> 16] << 8) | *dest];
            dest++;
            x_pos += x_step;
        }
        dest += skip;
        y_pos += y_step;
        x_pos = x_start;
        line = source + (y_pos >> 16) * 640;
    }

    if (DAT_00440198 == 0) {
        FUN_004093c0(target, left, top, width, height, 0xff);
    }
}
