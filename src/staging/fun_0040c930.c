#include "hexplore_types.h"

extern void *DAT_00445f68;
extern s32 DAT_00445fdc;
extern s32 DAT_00445fe0;

extern void FUN_004117b0(void *object);
extern void FUN_00421d40(s32 index);
extern void FUN_00415900(s32 value);

// @hexplore 0x0040c930
// src: EXE 0x0040c930
void FUN_0040c930(void)
{
    if (DAT_00445f68 != 0) {
        FUN_004117b0(DAT_00445f68);
        DAT_00445f68 = 0;
    }
    FUN_00421d40(DAT_00445fdc);
    FUN_00415900(DAT_00445fe0);
}
