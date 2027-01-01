#include "hexplore_types.h"

extern s32 DAT_0044e16c;
extern s32 DAT_0044e170;
extern s32 DAT_0044e174;
extern s32 DAT_0044e178;
extern s32 DAT_0044e17c;
extern s32 DAT_0044e1a0;
extern s32 DAT_004e5fe0;
extern s32 FUN_00416b80(void);

// @hexplore 0x00416bb0
// src: EXE 0x00416bb0
s32 FUN_00416bb0(void)
{
    s32 now;
    s32 elapsed;
    s32 result;

    if (DAT_0044e17c == 1) {
        return 1;
    }
    now = FUN_00416b80();
    elapsed = now - DAT_0044e178;
    if (DAT_0044e178 == 0 && DAT_0044e1a0 == 0) {
        DAT_0044e174 = 0;
        DAT_0044e1a0 = 1;
        return 3;
    }
    if (elapsed <= 0) {
        return 0;
    }
    if (DAT_004e5fe0 == 0) {
        DAT_0044e16c -= now - DAT_0044e170;
        now = FUN_00416b80();
        elapsed = now - DAT_0044e178;
    }
    if (DAT_004e5fe0 == 2) {
        DAT_0044e16c += (now - DAT_0044e170) >> 1;
        now = FUN_00416b80();
        elapsed = now - DAT_0044e178;
    }
    DAT_0044e170 = now;
    if (elapsed <= 0) {
        return 0;
    }
    if (elapsed < 100) {
        result = 1;
        DAT_0044e174 = now;
    } else if (elapsed < 200) {
        result = 3;
        DAT_0044e174 = now;
        DAT_0044e178 += 100;
    } else {
        result = 2;
        DAT_0044e178 += 100;
        DAT_0044e174 = DAT_0044e178;
    }
    return result;
}
