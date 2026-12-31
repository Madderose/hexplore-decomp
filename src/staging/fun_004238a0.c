#include "hexplore_types.h"

struct Fun004238a0Surface {
    u8 reserved_00[0x28];
    u8* pixels;
    u8 reserved_2c[0x5c];
    s32 pitch;
};

// @hexplore 0x004238a0
// src: EXE 0x004238a0
u32 FUN_004238a0(const struct Fun004238a0Surface* surface, s32 x, s32 y)
{
    return surface->pixels[y * surface->pitch + x];
}
