#include <ctype.h>
#include "hexplore_types.h"

// @sym ___mb_cur_max 0x004e6574
// @sym __pctype 0x004e6368
// @sym __isctype 0x0042ea40

// Hex digit value plus '0', using the CRT isdigit macro. Matches under /O2
// (no /G5), one of the accepted flag sets.
// @hexplore 0x0042d330
// src: EXE 0x0042d330
s32 FUN_0042d330(s32 ch)
{
    if (isdigit(ch)) {
        return ch;
    }
    return (ch & ~0x20) - 7;
}
