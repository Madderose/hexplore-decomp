/* <windows.h> is needed: without it MSVC rotates eax/ecx/edx. */
#include <windows.h>
#include "hexplore_types.h"

struct Fun0042e9d0Entry {
    u32 os_code;
    s32 errno_code;
};

extern struct Fun0042e9d0Entry DAT_004e61f8[45];
extern s32 DAT_004e6150;
extern s32 DAT_004e614c;

/* Behaves like the C runtime OS error to errno mapper. */
// @hexplore 0x0042e9d0
// src: CRT_LIB dosmap.obj::__dosmaperr
void __cdecl crt_dosmaperr(u32 os_error)
{
    s32 i;

    DAT_004e6150 = os_error;
    for (i = 0; i < 45; ++i) {
        if (DAT_004e61f8[i].os_code == os_error) {
            DAT_004e614c = DAT_004e61f8[i].errno_code;
            return;
        }
    }
    if (os_error >= 0x13 && os_error <= 0x24) {
        DAT_004e614c = 13;
        return;
    }
    if (os_error >= 0xbc && os_error <= 0xca) {
        DAT_004e614c = 8;
        return;
    }
    DAT_004e614c = 22;
}
