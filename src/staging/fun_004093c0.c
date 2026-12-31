#include "hexplore_types.h"

extern void FUN_00409160(s32 target, s32 x1, s32 y1, s32 x2, s32 y2, s32 color);

// @hexplore 0x004093c0
// src: EXE 0x004093c0
void FUN_004093c0(s32 target, s32 x, s32 y, s32 width, s32 height, s32 color)
{
    FUN_00409160(target, x, y, x + width - 1, y, color);
    FUN_00409160(target, x + width - 1, y, x + width - 1, y + height - 1, color);
    FUN_00409160(target, x, y + height - 1, x + width - 1, y + height - 1, color);
    FUN_00409160(target, x, y, x, y + height - 1, color);
}
