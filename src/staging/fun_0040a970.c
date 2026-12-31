#include "hexplore_types.h"

extern s32 DAT_004400e8;
extern s32 DAT_004e5f50;
extern s32 DAT_004e5f5c;
extern s32 DAT_004e5f60;

extern s32 FUN_004237b0(void);
extern void FUN_00423630(s32 a, s32 b, s32 flag);
extern void FUN_00422ce0(s32 a, s32 b, s32 c, s32 flag);

// @hexplore 0x0040a970
// src: EXE 0x0040a970
void FUN_0040a970(void)
{
    DAT_004400e8 = 0;
    if (DAT_004e5f60 != 0) {
        if (FUN_004237b0() != 0) {
            FUN_00423630(DAT_004e5f5c, DAT_004e5f50, 1);
        } else {
            FUN_00422ce0(DAT_004e5f5c, DAT_004e5f50, DAT_004e5f60, 1);
        }
    }
}
