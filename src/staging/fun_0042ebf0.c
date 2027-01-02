#include "hexplore_types.h"

extern s32 DAT_004e668c;
extern u8 DAT_004e6589[];
extern u8* FUN_0042bce0(u8* dest, const u8* source, u32 count);

// @hexplore 0x0042ebf0
// src: CRT_LIB mbsnbcpy.obj::__mbsnbcpy
u8* crt_mbsnbcpy(u8* dest, const u8* source, u32 count)
{
    u8* start = dest;

    if (DAT_004e668c == 0) {
        return FUN_0042bce0(dest, source, count);
    }

    while (count) {
        count--;
        if (DAT_004e6589[*source] & 4) {
            *dest++ = *source++;
            if (!count) {
                dest[-1] = '\0';
                break;
            }
            count--;
            if ((*dest++ = *source++) == '\0') {
                dest[-2] = '\0';
                break;
            }
        } else if ((*dest++ = *source++) == '\0') {
            break;
        }
    }

    while (count--) {
        *dest++ = '\0';
    }
    return start;
}
