#include <windows.h>
#include "hexplore_types.h"

// @sym __imp__GetStringTypeA@20 0x0059531c
// @sym __imp__GetStringTypeW@16 0x0059530c
// @sym __imp__MultiByteToWideChar@24 0x0059528c
extern s32 DAT_004e6b94;
extern u32 DAT_004e6ba0;
extern s32 DAT_004e6bb0;

extern void *FUN_00431c00(u32 count, u32 size);
extern void FUN_0042bb60(void *block);

// @hexplore 0x00430ad0
// src: CRT_LIB aw_str.obj::___crtGetStringTypeA
// ANSI character type query with a wide fallback, same shape as the C runtime wrapper.
s32 crt_get_string_type_a(u32 info_type, LPCSTR text, s32 length, u16 *char_types, s32 code_page, u32 locale)
{
    u16 probe;

    if (DAT_004e6b94 == 0) {
        if (GetStringTypeA(0, CT_CTYPE1, "\0", 1, &probe)) {
            DAT_004e6b94 = 2;
        } else if (GetStringTypeW(CT_CTYPE1, L"\0", 1, &probe)) {
            DAT_004e6b94 = 1;
        } else {
            return 0;
        }
    }
    if (DAT_004e6b94 == 2) {
        if (locale == 0) {
            locale = DAT_004e6ba0;
        }
        return GetStringTypeA(locale, info_type, text, length, char_types);
    }
    if (DAT_004e6b94 == 1) {
        s32 wide_length;
        s32 result = 0;
        u16 *wide_text = 0;

        if (code_page == 0) {
            code_page = DAT_004e6bb0;
        }
        wide_length = MultiByteToWideChar(code_page, MB_PRECOMPOSED | MB_ERR_INVALID_CHARS,
                                          text, length, NULL, 0);
        if (wide_length != 0) {
            wide_text = (u16 *)FUN_00431c00(sizeof(u16), wide_length);
            if (wide_text != 0) {
                s32 converted = MultiByteToWideChar(code_page, MB_PRECOMPOSED, text, length,
                                                    wide_text, wide_length);
                if (converted != 0) {
                    result = GetStringTypeW(info_type, wide_text, converted, char_types);
                }
            }
        }
        FUN_0042bb60(wide_text);
        return result;
    }
    /* No return here: the original leaves the mode flag in eax. An explicit return adds a store. */
}
