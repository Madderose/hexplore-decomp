#include "hexplore_types.h"

// @hexplore 0x00415d90
// src: EXE 0x00415d90
void FUN_00415d90(s32 *x, s32 *y, s32 angle)
{
    switch ((angle + 0x80) & 0x700) {
    case 0:
        (*x)++;
        break;
    case 0x100:
        (*x)++;
        (*y)++;
        break;
    case 0x200:
        (*y)++;
        break;
    case 0x300:
        (*x)--;
        (*y)++;
        break;
    case 0x400:
        (*x)--;
        break;
    case 0x500:
        (*x)--;
        (*y)--;
        break;
    case 0x600:
        (*y)--;
        break;
    case 0x700:
        (*x)++;
        (*y)--;
        break;
    }
}
