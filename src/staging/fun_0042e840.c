/* Dropping the CRT headers flips the operand order of the first compare. */
#include <windows.h>
#include <stdlib.h>
#include <errno.h>
#include <io.h>
#include "hexplore_types.h"

struct Fun0042e840IoInfo {
    long osfhnd;
    char osfile;
    char pipech;
};

extern int DAT_0058c680;
extern struct Fun0042e840IoInfo* DAT_0058c580[];
extern int DAT_004e61b0;
extern int DAT_004e614c;
extern unsigned long DAT_004e6150;

// @sym __imp__SetStdHandle@8 0x005952ac

/* Behaves like the C runtime routine that assigns an OS file handle slot. */
// @hexplore 0x0042e840
// src: CRT_LIB osfinfo.obj::__set_osfhnd
int __cdecl crt_set_osfhnd(int fh, long value)
{
    if ((unsigned)fh < (unsigned)DAT_0058c680 &&
        (DAT_0058c580[fh >> 5] + (fh & 0x1f))->osfhnd == (long)INVALID_HANDLE_VALUE) {
        if (DAT_004e61b0 == 1) {
            switch (fh) {
            case 0:
                SetStdHandle(STD_INPUT_HANDLE, (HANDLE)value);
                break;
            case 1:
                SetStdHandle(STD_OUTPUT_HANDLE, (HANDLE)value);
                break;
            case 2:
                SetStdHandle(STD_ERROR_HANDLE, (HANDLE)value);
                break;
            }
        }
        (DAT_0058c580[fh >> 5] + (fh & 0x1f))->osfhnd = value;
        return 0;
    }
    DAT_004e614c = 9;
    DAT_004e6150 = 0;
    return -1;
}
