#include "hexplore_types.h"

extern s32 DAT_0044e17c;
extern u32 DAT_0044e180;
extern u32 FUN_00416b50(void);

// @hexplore 0x00416cc0
// src: EXE 0x00416cc0
void FUN_00416cc0(void)
{
    if (DAT_0044e17c == 0) {
        DAT_0044e17c = 1;
        if (DAT_0044e180 == 0) {
            DAT_0044e180 = FUN_00416b50();
        }
    }
}
