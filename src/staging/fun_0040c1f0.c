#include "hexplore_types.h"
#include <string.h>

struct Fun0040c1f0Target {
    u8 reserved_00[0xb0];
    f64 value_x;
    f64 value_y;
};

extern s32 DAT_004d60b0[0x400];

// @hexplore 0x0040c1f0
// src: EXE 0x0040c1f0
struct Fun0040c1f0Target* FUN_0040c1f0(struct Fun0040c1f0Target* target, s32 x, s32 y)
{
    memset(DAT_004d60b0, -1, sizeof(DAT_004d60b0));
    target->value_x = x;
    target->value_y = y;
    return target;
}
