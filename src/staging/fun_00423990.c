#include "hexplore_types.h"

struct Fun00423990Grid {
    u8 reserved_00[0x24];
    u8* data;
    u8 reserved_28[0x60];
    s32 width;
    s32 height;
};

// @hexplore 0x00423990
// src: EXE 0x00423990
u8 FUN_00423990(const struct Fun00423990Grid* grid, s32 x, s32 y)
{
    if (x >= 0 && x < grid->width && y >= 0 && y < grid->height) {
        return grid->data[y * grid->width + x];
    }
    return 1;
}
