#include <stdio.h> /* affects register allocation */
#include <windows.h>
#include "hexplore_types.h"

// @sym __imp__LCMapStringA@24 0x00595310
// @sym __imp__LCMapStringW@24 0x00595288
// @sym __imp__MultiByteToWideChar@24 0x0059528c
// @sym __imp__WideCharToMultiByte@32 0x00595320

extern s32 DAT_004e6bc4;
extern u32 DAT_004e6bb0;

extern s32 FUN_00430ed0(const char* text, s32 max_length);
extern void* FUN_0042bae0(u32 size);
extern void FUN_0042bb60(void* block);

/* Same shape as the C runtime wrapper that maps an ANSI string. */
// @hexplore 0x00430ca0
// src: CRT_LIB aw_map.obj::___crtLCMapStringA
s32 crt_lc_map_string_a(LCID locale, DWORD map_flags, LPCSTR source, s32 source_length, LPSTR dest, s32 dest_length,
                 u32 code_page)
{
    s32 mapped_length;
    s32 wide_length;
    WCHAR* wide_dest;
    WCHAR* wide_source;

    if (DAT_004e6bc4 == 0) {
        if (LCMapStringA(0, LCMAP_LOWERCASE, "", 1, NULL, 0)) {
            DAT_004e6bc4 = 2;
        } else if (LCMapStringW(0, LCMAP_LOWERCASE, L"", 1, NULL, 0)) {
            DAT_004e6bc4 = 1;
        } else {
            return 0;
        }
    }

    if (source_length > 0) {
        source_length = FUN_00430ed0(source, source_length);
    }

    if (DAT_004e6bc4 == 2) {
        return LCMapStringA(locale, map_flags, source, source_length, dest, dest_length);
    }

    if (DAT_004e6bc4 == 1) {
        wide_dest = NULL;
        if (code_page == 0) {
            code_page = DAT_004e6bb0;
        }

        wide_length = MultiByteToWideChar(code_page, MB_PRECOMPOSED | MB_ERR_INVALID_CHARS, source, source_length,
                                          NULL, 0);
        if (wide_length == 0) {
            return 0;
        }
        wide_source = (WCHAR*)FUN_0042bae0(wide_length * sizeof(WCHAR));
        if (wide_source == NULL) {
            return 0;
        }

        if (MultiByteToWideChar(code_page, MB_PRECOMPOSED, source, source_length, wide_source, wide_length) == 0) {
            goto failure;
        }
        mapped_length = LCMapStringW(locale, map_flags, wide_source, wide_length, NULL, 0);
        if (mapped_length == 0) {
            goto failure;
        }

        if (map_flags & LCMAP_SORTKEY) {
            if (dest_length != 0) {
                if (dest_length < mapped_length) {
                    goto failure;
                }
                if (LCMapStringW(locale, map_flags, wide_source, wide_length, (LPWSTR)dest, dest_length) == 0) {
                    goto failure;
                }
            }
        } else {
            wide_dest = (WCHAR*)FUN_0042bae0(mapped_length * sizeof(WCHAR));
            if (wide_dest == NULL) {
                goto failure;
            }
            if (LCMapStringW(locale, map_flags, wide_source, wide_length, wide_dest, mapped_length) == 0) {
                goto failure;
            }
            if (dest_length == 0) {
                mapped_length = WideCharToMultiByte(code_page, WC_COMPOSITECHECK | WC_SEPCHARS, wide_dest,
                                                    mapped_length, NULL, 0, NULL, NULL);
                if (mapped_length == 0) {
                    goto failure;
                }
            } else {
                mapped_length = WideCharToMultiByte(code_page, WC_COMPOSITECHECK | WC_SEPCHARS, wide_dest,
                                                    mapped_length, dest, dest_length, NULL, NULL);
                if (mapped_length == 0) {
                    goto failure;
                }
            }
        }

        FUN_0042bb60(wide_source);
        FUN_0042bb60(wide_dest);
        return mapped_length;

    failure:
        FUN_0042bb60(wide_source);
        FUN_0042bb60(wide_dest);
        return 0;
    }

}
