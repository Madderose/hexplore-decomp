#include "hexplore_types.h"

struct Fun004238d0Surface {
    u8 reserved_00[0x24];
    u8* data;
    u8 reserved_28[0x60];
    s32 width;
    s32 height;
};

// @hexplore 0x004238d0
// src: EXE 0x004238d0
u8 FUN_004238d0(struct Fun004238d0Surface* surface, s32 x, s32 y, u8 value)
{
    if (x >= 0 && x < surface->width && y >= 0 && surface->height > y) {
        surface->data[y * surface->width + x] = value;
    }
    return value;
}
