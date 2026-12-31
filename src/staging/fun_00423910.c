#include "hexplore_types.h"

struct Fun00423910Surface {
    u8 reserved_00[0x24];
    u8* data;
    u8 reserved_28[0x60];
    s32 width;
    s32 height;
};

// @hexplore 0x00423910
// src: EXE 0x00423910
u8 FUN_00423910(struct Fun00423910Surface* surface, s32 x, s32 y, u8 mask)
{
    if (x >= 0 && x < surface->width && y >= 0 && y < surface->height) {
        surface->data[y * surface->width + x] |= mask;
    }
    return 0;
}
