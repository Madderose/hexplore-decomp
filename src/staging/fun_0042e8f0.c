/* <windows.h> provides SetStdHandle and the standard handle ids. */
#include <windows.h>
#include "hexplore_types.h"

struct Fun0042e8f0IoInfo {
    s32 osfhnd;
    u8 osfile;
    u8 reserved_05[3];
};

extern u32 DAT_0058c680;
extern struct Fun0042e8f0IoInfo* DAT_0058c580[];
extern s32 DAT_004e61b0;
extern s32 DAT_004e614c;
extern s32 DAT_004e6150;

// @sym __imp__SetStdHandle@8 0x005952ac

/* Behaves like the C runtime routine that frees an OS file handle slot. */
// @hexplore 0x0042e8f0
// src: CRT_LIB osfinfo.obj::__free_osfhnd
s32 __cdecl crt_free_osfhnd(s32 fh)
{
    if ((u32)fh < DAT_0058c680 &&
        (DAT_0058c580[fh >> 5][fh & 0x1f].osfile & 1) &&
        DAT_0058c580[fh >> 5][fh & 0x1f].osfhnd != -1) {
        if (DAT_004e61b0 == 1) {
            switch (fh) {
            case 0:
                SetStdHandle(STD_INPUT_HANDLE, 0);
                break;
            case 1:
                SetStdHandle(STD_OUTPUT_HANDLE, 0);
                break;
            case 2:
                SetStdHandle(STD_ERROR_HANDLE, 0);
                break;
            }
        }
        DAT_0058c580[fh >> 5][fh & 0x1f].osfhnd = -1;
        return 0;
    }
    DAT_004e614c = 9;
    DAT_004e6150 = 0;
    return -1;
}
