#include "hexplore_types.h"

extern s32 FUN_00416d40(void);
extern void FUN_00416cf0(void);

// @hexplore 0x00414bc0
// src: EXE 0x00414bc0
void FUN_00414bc0(void)
{
    if (FUN_00416d40() != 0) {
        FUN_00416cf0();
    }
}
