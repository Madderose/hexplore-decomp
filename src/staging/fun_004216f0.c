/* MSVC 4.1 operand order here depends on the declarations seen first; the
   byte match needs both of these standard headers. */
#include <windows.h>
#include <stdio.h>

#include "hexplore_types.h"

struct Fun004216f0Rect {
    s32 x;
    s32 y;
    s32 width;
    s32 height;
};

// @hexplore 0x004216f0
// src: EXE 0x004216f0
s32 FUN_004216f0(s32 x, s32 y, const struct Fun004216f0Rect* rect)
{
    if (rect->x <= x && y >= rect->y && rect->width + rect->x >= x &&
        rect->height + rect->y >= y) {
        return 1;
    }
    return 0;
}
