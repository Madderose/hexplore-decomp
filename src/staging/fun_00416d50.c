#include "hexplore_types.h"

// @hexplore 0x00416d50
// src: EXE 0x00416d50
extern s32 DAT_0044e188;
extern s32 DAT_0044e18c;
extern s32 DAT_0044e174;

s32 FUN_00416d50(void)
{
    if (DAT_0044e188 == 1) {
        return DAT_0044e18c;
    }
    return DAT_0044e174;
}
