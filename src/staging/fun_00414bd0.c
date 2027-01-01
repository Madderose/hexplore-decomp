#include "hexplore_types.h"
#include <string.h>

extern s32 DAT_004e5fb8;
extern void *DAT_0044cd10;
extern u8 DAT_004eb750[];

extern void FUN_00415900(void *ptr);
extern void *FUN_00416850(void);
extern void FUN_004168b0(void);
extern void FUN_0042ad00(void);
extern void FUN_004227d0(void);
extern void FUN_0040a9d0(void);
extern void FUN_00412bf0(s32 flag);
extern void FUN_00406c80(void *buf);
extern void *FUN_004157d0(s32 size, s32 flags);
extern void FUN_00412d50(void *dst);

// @hexplore 0x00414bd0
// src: EXE 0x00414bd0
void FUN_00414bd0(void)
{
    if (DAT_004e5fb8 == 0) {
        if (DAT_0044cd10 != 0) {
            FUN_00415900(DAT_0044cd10);
            DAT_0044cd10 = 0;
        }
    } else if (DAT_0044cd10 != 0) {
        void *dst = FUN_00416850();
        memcpy(dst, DAT_0044cd10, 0x4b000);
        FUN_004168b0();
    } else {
        void *src;
        FUN_0042ad00();
        FUN_004227d0();
        FUN_0040a9d0();
        FUN_00412bf0(0);
        FUN_00406c80(DAT_004eb750);
        DAT_0044cd10 = FUN_004157d0(0x4b000, 0x8001);
        src = FUN_00416850();
        FUN_00412d50(src);
        memcpy(DAT_0044cd10, src, 0x4b000);
        FUN_004168b0();
    }
}
