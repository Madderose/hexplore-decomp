#include "hexplore_types.h"

extern s32 DAT_00440080;
extern u8 DAT_004e7188[];
extern void FUN_004168d0(void* arg);

// @hexplore 0x00406b20
// src: EXE 0x00406b20
s32 FUN_00406b20(void)
{
    if (DAT_00440080 != 0) {
        FUN_004168d0(&DAT_004e7188);
        DAT_00440080 = 0;
    }
    return 0;
}
