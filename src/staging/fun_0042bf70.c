#include "hexplore_types.h"

extern s32 DAT_004e61ac;
extern void (*DAT_004e61a8)(s32);
extern void FUN_0042f640(void);
extern void FUN_0042f680(s32 arg0);

// @hexplore 0x0042bf70
// src: EXE 0x0042bf70
void FUN_0042bf70(s32 arg0)
{
    if (DAT_004e61ac == 1) {
        FUN_0042f640();
    }
    FUN_0042f680(arg0);
    DAT_004e61a8(0xff);
}
