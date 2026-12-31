#include "hexplore_types.h"
#include "hexplore_globals.h"
#include "hexplore_funcs.h"

struct Fun00423a50Grid {
    u8 reserved_00[0x1c];
    u8* mask_cells;
    u8* kind_cells;
    u8 reserved_24[0x64];
    s32 width;
    s32 height;
};

/* MSVC 4.1 register choice and compare operand order depend on the order of
   the local declarations below; keep that order. */
extern "C" {

extern u8 FUN_00423910(struct Fun00423a50Grid* grid, s32 x, s32 y, u8 mask);

// @hexplore 0x00423a50
// src: EXE 0x00423a50
void FUN_00423a50(struct Fun00423a50Grid* grid, u32 select_mask, s32 kind, u8 mask)
{
    u8* mask_cell = grid->mask_cells;
    u8* kind_cell = grid->kind_cells;
    s32 width = grid->width;
    s32 y;
    s32 height = grid->height;
    s32 x;

    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            if ((*mask_cell & select_mask) && *kind_cell == kind) {
                FUN_00423910(grid, x, y, mask);
            }
            mask_cell++;
            kind_cell++;
        }
    }
}

} // extern "C"
