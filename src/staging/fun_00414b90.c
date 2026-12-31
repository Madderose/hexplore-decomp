#include "hexplore_types.h"

extern void FUN_00416cc0(void);
extern s32 DAT_004e5fbc;
extern s32 DAT_004e5fc0;
extern s32 DAT_004e5fc4;
extern s32 DAT_004e5fc8;
extern s32 DAT_004e5fcc;
extern s32 DAT_004e60c8;
extern s32 DAT_004e60dc;

// @hexplore 0x00414b90
// src: EXE 0x00414b90
void FUN_00414b90(void)
{
    FUN_00416cc0();
    DAT_004e5fc4 = 0;
    DAT_004e5fbc = 0;
    DAT_004e5fc0 = 0;
    DAT_004e5fc8 = 0;
    DAT_004e5fcc = 0;
    DAT_004e60c8 = 0;
    DAT_004e60dc = -1;
}
