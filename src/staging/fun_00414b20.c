#include "hexplore_types.h"

extern s32 DAT_004e5fc4;
extern s32 DAT_004e5f58;
extern s32 DAT_004e5fe0;
extern s32 FUN_0040a650(s32 first, s32 second);

// @hexplore 0x00414b20
// src: EXE 0x00414b20
void FUN_00414b20(s32 mode)
{
    if (!(DAT_004e5fc4 & 1)) {
        return;
    }

    switch (mode) {
    case 5:
        DAT_004e5fe0 = 0;
        FUN_0040a650(DAT_004e5f58, 0x19);
        break;
    case 6:
        DAT_004e5fe0 = 1;
        FUN_0040a650(DAT_004e5f58, 0x1a);
        break;
    case 7:
        DAT_004e5fe0 = 2;
        FUN_0040a650(DAT_004e5f58, 0x18);
        break;
    }
}
