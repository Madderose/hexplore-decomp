#include "hexplore_types.h"

extern s32 DAT_00573a30;
extern s32 DAT_0044c4f8;
extern s32 DAT_00574a20;
extern s32 DAT_00573a08;
extern s32 DAT_00573a00[];

extern s32 FUN_00416b10(void);
extern void FUN_004165f0(s32 *ptr, s32 a, s32 b, s32 *c, s32 d, s32 e, s32 f, s32 g);

// @hexplore 0x004129b0
// src: EXE 0x004129b0
void FUN_004129b0(s32 arg)
{
    if (DAT_00573a30 != 0) {
        s32 now = FUN_00416b10();
        s32 extra = 0;

        if (DAT_00573a30 > 2) {
            extra = (DAT_00573a30 - 2) * 1000;
        }
        extra += DAT_0044c4f8;
        extra += 10000;
        if (now > extra) {
            DAT_00573a30 = 0;
            return;
        }
        if (DAT_00574a20 == 0) {
            FUN_004165f0(DAT_00573a00, 0, DAT_00573a30, &DAT_00573a30,
                         1, arg, DAT_00573a08, 0x5b);
        }
    }
}
