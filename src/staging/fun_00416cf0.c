#include "hexplore_types.h"

extern s32 DAT_0044e16c;
extern s32 DAT_0044e17c;
extern s32 DAT_0044e180;
extern s32 DAT_0044e190;
extern s32 FUN_00416b50(void);

// @hexplore 0x00416cf0
// src: EXE 0x00416cf0
void FUN_00416cf0(void)
{
    if (DAT_0044e17c) {
        if (DAT_0044e190) {
            DAT_0044e190 = 0;
            DAT_0044e180 = 0;
            DAT_0044e17c = 0;
        } else {
            DAT_0044e17c = 0;
            DAT_0044e16c += FUN_00416b50() - DAT_0044e180;
            DAT_0044e180 = 0;
        }
    }
}
