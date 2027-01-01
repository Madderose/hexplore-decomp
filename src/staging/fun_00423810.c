#include "hexplore_types.h"

typedef struct Fun00423810Surface {
    u8 reserved_00[0x28];
    u8 *kind_cells;
    u8 reserved_2c[0x58];
    u16 *pixels;
    s32 width;
    s32 height;
} Fun00423810Surface;

extern s32 DAT_004e5fe4;

extern s32 FUN_00419900(Fun00423810Surface *surface, s32 mode, s32 value);
extern void FUN_0040b810(Fun00423810Surface *surface, s32 flag);

// @hexplore 0x00423810
// src: EXE 0x00423810
void FUN_00423810(Fun00423810Surface *surface, s32 kind)
{
    u32 count;
    u16 *pixels;
    u8 *kind_cell;
    s32 found = 0;

    pixels = surface->pixels;
    kind_cell = surface->kind_cells;
    count = surface->height * surface->width;

    while (count != 0) {
        if (*kind_cell == kind && (*pixels & 0x8000)) {
            found = 1;
            break;
        }
        count--;
        pixels++;
        kind_cell++;
    }
    if (found == 1) {
        while (count != 0) {
            if (*kind_cell == kind) {
                *pixels &= 0x3fff;
            }
            count--;
            pixels++;
            kind_cell++;
        }
        if (FUN_00419900(surface, 8, DAT_004e5fe4) != -1) {
            FUN_0040b810(surface, 0);
        }
    }
}
