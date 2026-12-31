#include "hexplore_types.h"

// @hexplore 0x00416d70
// src: EXE 0x00416d70
extern s32 DAT_0044e188;
extern s32 DAT_0044e18c;
extern s32 DAT_0044e178;

s32 FUN_00416d70(void)
{
    if (DAT_0044e188 == 1) {
        return DAT_0044e18c;
    }
    return DAT_0044e178;
}
