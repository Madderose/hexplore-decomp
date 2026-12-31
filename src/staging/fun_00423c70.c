#include "hexplore_types.h"

typedef struct Fun00423c70Surface {
    u8 reserved_00[0x84];
    u16 *pixels;
    s32 width;
    s32 height;
} Fun00423c70Surface;

extern s32 DAT_004e5fe4;

extern s32 FUN_00419900(Fun00423c70Surface *surface, s32 mode, s32 value);
extern void FUN_0040b810(Fun00423c70Surface *surface, s32 flag);

// @hexplore 0x00423c70
// src: EXE 0x00423c70
void FUN_00423c70(Fun00423c70Surface *surface)
{
    u32 count;
    u16 *pixels;
    s32 found = 0;

    pixels = surface->pixels;
    count = surface->height * surface->width;

    while (count != 0) {
        if (*pixels & 0x8000) {
            found = 1;
            break;
        }
        count--;
        pixels++;
    }
    if (found == 1) {
        while (count != 0) {
            if (*pixels & 0x8000) {
                *pixels &= 0x3fff;
            }
            count--;
            pixels++;
        }
        if (FUN_00419900(surface, 8, DAT_004e5fe4) != -1) {
            FUN_0040b810(surface, 0);
        }
    }
}
