#include <windows.h>
#include "hexplore_types.h"

extern s32 DAT_004e6ba0;
extern s32 DAT_004e614c;
extern s32 DAT_004e6574;
extern u32 DAT_004e6bb0;
// @sym __imp__WideCharToMultiByte@32 0x00595320

// @hexplore 0x00430890
// src: CRT_LIB wctomb.obj::_wctomb
s32 crt_wctomb(char* dest, u16 wide_char)
{
    BOOL used_default;
    s32 size;

    if (dest == 0) {
        return 0;
    }
    if (DAT_004e6ba0 == 0) {
        if (wide_char > 255) {
            DAT_004e614c = 42;
            return -1;
        }
        *dest = (char)wide_char;
        return 1;
    }
    used_default = 0;
    size = WideCharToMultiByte(DAT_004e6bb0, WC_COMPOSITECHECK | WC_SEPCHARS,
                               &wide_char, 1, dest, DAT_004e6574, NULL,
                               &used_default);
    if (size == 0 || used_default) {
        DAT_004e614c = 42;
        size = -1;
    }
    return size;
}
