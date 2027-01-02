#include "hexplore_types.h"

// @hexplore 0x0042f8d0
// src: CRT_LIB ieee87.obj::__abstract_cw
u32 crt_abstract_cw(u16 flags)
{
    u32 result = 0;

    if (flags & 0x1) {
        result = 0x10;
    }
    if (flags & 0x4) {
        result |= 0x8;
    }
    if (flags & 0x8) {
        result |= 0x4;
    }
    if (flags & 0x10) {
        result |= 0x2;
    }
    if (flags & 0x20) {
        result |= 0x1;
    }
    if (flags & 0x2) {
        result |= 0x80000;
    }
    switch (flags & 0xc00) {
    case 0x400:
        result |= 0x100;
        break;
    case 0x800:
        result |= 0x200;
        break;
    case 0xc00:
        result |= 0x300;
        break;
    }
    switch (flags & 0x300) {
    case 0:
        result |= 0x20000;
        break;
    case 0x200:
        result |= 0x10000;
        break;
    }
    if (flags & 0x1000) {
        result |= 0x40000;
    }
    return result;
}
