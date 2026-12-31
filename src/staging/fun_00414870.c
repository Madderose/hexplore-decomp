#include "hexplore_types.h"

extern s32 DAT_004e5fe4;
extern s32 FUN_00414890(s32 context, s32 value);

// @hexplore 0x00414870
// src: EXE 0x00414870
s32 FUN_00414870(s32 value)
{
    return FUN_00414890(DAT_004e5fe4, value);
}
