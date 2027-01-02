#include <stdlib.h>

#include "hexplore_types.h"

extern "C" {
extern s32 DAT_004e6ba0;
extern u16* DAT_004e6368;
/* __mb_cur_max is declared by <stdlib.h>. */
// @sym ___mb_cur_max 0x004e6574
extern u32 DAT_004e6bb0;
extern s32 DAT_004e614c;

// @sym __imp__MultiByteToWideChar@24 0x0059528c
__declspec(dllimport) s32 __stdcall MultiByteToWideChar(u32 code_page, u32 flags,
    const char* text, s32 text_length, u16* wide_text, s32 wide_length);
s32 crt_mbtowc(u16* wide_out, const char* text, u32 count);
}

// @hexplore 0x00430230
// src: CRT_LIB mbtowc.obj::_mbtowc
// Behaves as the C runtime mbtowc.
s32 crt_mbtowc(u16* wide_out, const char* text, u32 count)
{
    if (text == 0 || count == 0) {
        return 0;
    }
    if (*text == 0) {
        if (wide_out != 0) {
            *wide_out = 0;
        }
        return 0;
    }
    if (DAT_004e6ba0 == 0) {
        if (wide_out != 0) {
            *wide_out = (u16)(u8)*text;
        }
        return 1;
    }
    if (DAT_004e6368[(u8)*text] & 0x8000) {
        if (__mb_cur_max <= 1 || (s32)count < __mb_cur_max ||
            !MultiByteToWideChar(DAT_004e6bb0, 9, text, __mb_cur_max, wide_out, wide_out != 0)) {
            if (count < (u32)__mb_cur_max || text[1] == 0) {
                DAT_004e614c = 42;
                return -1;
            }
        }
        return __mb_cur_max;
    } else {
        if (!MultiByteToWideChar(DAT_004e6bb0, 9, text, 1, wide_out, wide_out != 0)) {
            DAT_004e614c = 42;
            return -1;
        }
        return 1;
    }
}
