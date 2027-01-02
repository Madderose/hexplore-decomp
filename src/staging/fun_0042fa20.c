#include "hexplore_types.h"

extern s32 DAT_004e6ba0;
extern s32 DAT_004e6574;
extern u16 *DAT_004e6368;

extern s32 FUN_0042ea40(s32 ch, s32 mask);
extern s32 FUN_00430ca0(s32 locale, u32 flags, const u8 *source, s32 source_size,
                        u8 *dest, s32 dest_size, s32 code_page);

// @hexplore 0x0042fa20
// src: CRT_LIB tolower.obj::_tolower
s32 crt_tolower(s32 ch)
{
    s32 size;
    u8 source[3];
    u8 dest[3];

    if (DAT_004e6ba0 == 0) {
        if (ch >= 'A' && ch <= 'Z') {
            ch += 'a' - 'A';
        }
        return ch;
    }
    if (ch < 256) {
        if (!(DAT_004e6574 > 1 ? FUN_0042ea40(ch, 1) : DAT_004e6368[ch] & 1)) {
            return ch;
        }
    }
    if (DAT_004e6368[(u8)(ch >> 8)] & 0x8000) {
        source[0] = (u8)(ch >> 8);
        source[1] = (u8)ch;
        source[2] = 0;
        size = 2;
    } else {
        source[0] = (u8)ch;
        source[1] = 0;
        size = 1;
    }
    size = FUN_00430ca0(DAT_004e6ba0, 0x100, source, size, dest, 3, 0);
    if (size == 0) {
        return ch;
    }
    if (size == 1) {
        return dest[0];
    }
    return dest[0] | (dest[1] << 8);
}
