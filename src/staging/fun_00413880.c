#include "hexplore_types.h"

// @hexplore 0x00413880
// src: EXE 0x00413880
s32 FUN_00413880(u32 input, u32* out_flags, s32* out_angle)
{
    *out_flags = 0;
    *out_angle = -1;
    if (input & 0x08) {
        *out_flags |= 1;
        *out_angle = 0x400;
        if (input & 0x10) {
            *out_angle = 0x300;
        } else if (input & 0x40) {
            *out_angle = 0x500;
        }
    }
    if (input & 0x20) {
        *out_flags |= 4;
        *out_angle = 0;
        if (input & 0x10) {
            *out_angle = -0x100;
        } else if (input & 0x40) {
            *out_angle = 0x100;
        }
    }
    if (input & 0x10) {
        *out_flags |= 2;
        if (*out_angle == -1) {
            *out_angle = 0x200;
        }
    }
    if (input & 0x40) {
        *out_flags |= 8;
        if (*out_angle == -1) {
            *out_angle -= 0x200;
        }
    }
    if (*out_flags == 0) {
        *out_angle = -1;
        return 0;
    }
    *out_angle &= 0x7ff;
    return 1;
}
