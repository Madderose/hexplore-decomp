#include "hexplore_types.h"

extern void FUN_00408d70(void* arg);

// @hexplore 0x00409120
// src: EXE 0x00409120
void FUN_00409120(const u32* flags, void* arg)
{
    if ((*flags & 1) != 0) {
        FUN_00408d70(arg);
    }
}
