#include "hexplore_types.h"

extern s32 DAT_0044c4e4;
extern s32 DAT_0044c4ec;
extern void *DAT_00574a18;

extern void FUN_00421d40(s32 index);
extern void FUN_00416080(void **ptr_slot);
extern void FUN_00415900(s32 value);

// @hexplore 0x00412180
// src: EXE 0x00412180
void FUN_00412180(void)
{
    FUN_00421d40(DAT_0044c4e4);
    FUN_00416080(&DAT_00574a18);
    FUN_00415900(DAT_0044c4ec);
}
