#include "hexplore_types.h"

extern s32 DAT_0044e130;
extern s32 DAT_0044e134;
extern s32 DAT_0044e148;
extern s32 DAT_0044e14c;
extern s32 DAT_0044e150;
extern s32 DAT_0044e154;
extern s32 DAT_0044e158;

extern void *FUN_00416850(void);
extern void FUN_004168b0(void);
extern void FUN_004093c0(s32 target, s32 x, s32 y, s32 width, s32 height, s32 color);

// @hexplore 0x00420f90
// src: EXE 0x00420f90
void FUN_00420f90(void)
{
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
    s32 target;
    s32 saved_x;
    s32 saved_y;

    if (DAT_0044e158 == 0) {
        return;
    }
    left = DAT_0044e150;
    top = DAT_0044e154;
    right = DAT_0044e148;
    bottom = DAT_0044e14c;
    if (DAT_0044e150 > right) {
        left = right;
        right = DAT_0044e150;
    }
    if (DAT_0044e154 > bottom) {
        top = bottom;
        bottom = DAT_0044e154;
    }
    target = (s32)FUN_00416850();
    saved_x = DAT_0044e130;
    saved_y = DAT_0044e134;
    DAT_0044e130 = 0x5a;
    DAT_0044e134 = 0x186;
    if (DAT_0044e158 == 3) {
        FUN_004093c0(target, left, top, right - left + 1, bottom - top + 1, 0xff);
    } else if (DAT_0044e158 == 2) {
        FUN_004093c0(target, left, top, right - left + 1, bottom - top + 1, 0x43);
    }
    DAT_0044e130 = saved_x;
    DAT_0044e134 = saved_y;
    FUN_004168b0();
}
