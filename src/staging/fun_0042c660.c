#include <string.h>

#include "hexplore_types.h"

extern void FUN_0042b860(char* destination, char* source, u32 size);

// @hexplore 0x0042c660
// src: CRT_LIB cvt.obj::__shift
void crt_shift(char* text, s32 offset)
{
    if (offset != 0) {
        FUN_0042b860(text + offset, text, strlen(text) + 1);
    }
}
