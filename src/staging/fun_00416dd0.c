#include "hexplore_types.h"

extern u32 DAT_004e5fb0;
extern s32 DAT_0044e194;
extern s32 DAT_0044e198;
extern s32 FUN_00416b10(void);

// @hexplore 0x00416dd0
// src: EXE 0x00416dd0
void FUN_00416dd0(void)
{
    s32 now;

    if (DAT_004e5fb0 & 1) {
        now = FUN_00416b10();
        if (DAT_0044e194 + 100 < now) {
            DAT_0044e198++;
            DAT_0044e194 = now;
        }
    }
}
