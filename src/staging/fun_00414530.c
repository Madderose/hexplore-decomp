#include "hexplore_types.h"

struct Fun00414530Rect {
    s32 x;
    s32 y;
    s32 width;
    s32 height;
};

extern struct Fun00414530Rect DAT_004e5f78;
extern struct Fun00414530Rect DAT_004e5f90;

extern void FUN_004214f0(s32 count);
extern void FUN_00421580(s32 index, s32 value_00, s32 value_04, s32 value_08,
                         s32 value_0c, s32 value_14);

// @hexplore 0x00414530
// src: EXE 0x00414530
void FUN_00414530(void)
{
    FUN_004214f0(25);
    FUN_00421580(0, 1, 1, 150, 90, 2);
    FUN_00421580(0, 0, 90, 640, 300, 1);
    FUN_00421580(0, 614, 1, 25, 25, 5);
    FUN_00421580(0, 614, 27, 25, 25, 6);
    FUN_00421580(0, 614, 53, 25, 25, 7);
    FUN_00421580(0, 1, 1, 637, 89, 3);
    FUN_00421580(0, 268, 391, 108, 86, 8);
    FUN_00421580(0, 1, 390, 637, 88, 4);

    DAT_004e5f78.x = 236;
    DAT_004e5f78.y = 305;
    DAT_004e5f78.width = 80;
    DAT_004e5f78.height = 40;
    DAT_004e5f90.x = 324;
    DAT_004e5f90.y = 305;
    DAT_004e5f90.width = 80;
    DAT_004e5f90.height = 40;
}
