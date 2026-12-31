#include "hexplore_types.h"

extern s32 FUN_004237b0(void);
extern void FUN_004235e0(void);

// @hexplore 0x0040a9d0
// src: EXE 0x0040a9d0
void FUN_0040a9d0(void)
{
    if (FUN_004237b0() != 0) {
        FUN_004235e0();
    }
}
