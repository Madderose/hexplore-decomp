#include <windows.h> /* affects register allocation */
#include "hexplore_types.h"

typedef struct Fun0040b810Source {
    u8 unknown_000[0x2c];
    u8* pixels;
    u8 unknown_030[0x54];
    u16* cells;
    s32 width;
    s32 height;
} Fun0040b810Source;

extern u8* DAT_00440150;
extern s32 DAT_00440154;
extern s32 DAT_00440158;
extern s32 DAT_0044015c;
extern s32 DAT_00440160;
extern s32 DAT_00440164;
extern s32 DAT_004dbcf4;
extern void FUN_0040ba20(s32 value);

// @hexplore 0x0040b810
// src: EXE 0x0040b810
void FUN_0040b810(Fun0040b810Source* source, s32 mode)
{
    s32 x_fixed;
    s32 y_fixed;
    s32 x_step;
    s32 y_step;
    s32 row;
    s32 column;
    u16* cell;
    u8* pixel;
    u8* dest;

    if (source->height <= 90) {
        DAT_0044015c = source->width;
        DAT_00440160 = source->height;
        cell = source->cells + source->width - 1;
        pixel = source->pixels;
        if (pixel == 0) {
            return;
        }
        dest = DAT_00440150;
        for (row = source->height; row != 0; row--) {
            for (column = source->width; column != 0; column--) {
                if (*cell & 0x9000) {
                    *dest = 0x48;
                } else {
                    *dest = *pixel;
                }
                cell--;
                dest++;
                pixel++;
            }
            cell += source->width * 2;
        }
    } else {
        DAT_0044015c = source->width * 90 / source->height;
        DAT_00440160 = 90;
        x_step = (source->width << 16) / DAT_0044015c;
        y_step = (source->height << 16) / 90;
        dest = DAT_00440150;
        y_fixed = 0;
        pixel = source->pixels;
        cell = source->cells;
        for (row = 0; row < DAT_00440160; row++) {
            x_fixed = (source->width - 1) << 16;
            for (column = 0; column < DAT_0044015c; column++) {
                if (cell[x_fixed >> 16] & 0x9000) {
                    *dest = 0x48;
                } else {
                    *dest = *pixel;
                }
                x_fixed -= x_step;
                dest++;
                pixel++;
            }
            y_fixed += y_step;
            cell = source->cells + (y_fixed >> 16) * source->width;
        }
    }
    if (mode == 1) {
        if (DAT_0044015c <= 150) {
            DAT_00440154 = ((150 - DAT_0044015c) >> 1) + 1;
        } else {
            DAT_00440154 = 1 - ((DAT_0044015c - 150) >> 1);
        }
        if (DAT_00440160 <= 90) {
            DAT_00440158 = ((90 - DAT_00440160) >> 1) + 1;
        } else {
            DAT_00440158 = 1 - ((DAT_00440160 - 90) >> 1);
        }
    }
    DAT_00440164 = 0;
    FUN_0040ba20(DAT_004dbcf4);
}
