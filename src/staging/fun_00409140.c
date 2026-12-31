#include "hexplore_types.h"

extern void FUN_00408fe0(void* arg);

// @hexplore 0x00409140
// src: EXE 0x00409140
void FUN_00409140(const u32* flags, void* arg)
{
    if ((*flags & 1) != 0) {
        FUN_00408fe0(arg);
    }
}
