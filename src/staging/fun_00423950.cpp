/* MSVC 4.1 register choice here depends on the declarations seen first; the
   byte match needs the shared headers below. */
#include "hexplore_types.h"
#include "hexplore_globals.h"
#include "hexplore_funcs.h"

struct Fun00423950Grid {
    u8 reserved_00[0x24];
    u8* cells;
    u8 reserved_28[0x60];
    s32 width;
    s32 height;
};

extern "C" {

// @hexplore 0x00423950
// src: EXE 0x00423950
u8 FUN_00423950(struct Fun00423950Grid* grid, s32 x, s32 y, u8 mask)
{
    if (x >= 0 && grid->width > x && y >= 0 && grid->height > y) {
        grid->cells[grid->width * y + x] &= ~mask;
    }
    return 0;
}

} // extern "C"
