#include "hexplore_types.h"

struct Fun00421550Entry {
    s32 handle;
    s32 field_004;
    s32 field_008;
};

extern struct Fun00421550Entry DAT_004d5de0[4];
extern void FUN_00415900(s32 handle);

// @hexplore 0x00421550
// src: EXE 0x00421550
void FUN_00421550(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (DAT_004d5de0[i].handle != 0) {
            FUN_00415900(DAT_004d5de0[i].handle);
        }
        DAT_004d5de0[i].field_004 = 0;
        DAT_004d5de0[i].field_008 = 0;
    }
}
