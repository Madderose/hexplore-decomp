#include "hexplore_types.h"

extern s32 DAT_004e5fb8;
extern u8 DAT_004eb750[];
extern s32 DAT_004dbcf8;
extern u8 DAT_0044cac8[];
extern u8 DAT_004ecaa0[];
extern s32 DAT_0044e118;
extern s32 DAT_004e5fc4;
extern s32 DAT_004e5fac;
extern s32 DAT_004e60c8;

extern void FUN_00406990(void *arg);
extern void FUN_004069e0(void);
extern s32 FUN_00406a10(void);
extern void FUN_00406b00(void);
extern void FUN_00406b20(void);
extern s32 FUN_00406b50(void);
extern void FUN_00406c70(void *arg);
extern void FUN_00406c80(void *arg);
extern void FUN_00414b90(void);
extern void FUN_00414bc0(void);
extern s32 FUN_00415b40(void);
extern void FUN_00416710(s32 arg);
extern void *FUN_00416850(void);
extern void FUN_004168b0(void);
extern void FUN_004168d0(void *arg);
extern void FUN_00416b20(void);
extern s32 FUN_00416b40(void);
extern void FUN_00422b50(void);
extern void FUN_00422bb0(void);
extern void FUN_004235e0(void);
extern void FUN_0042ad00(void);

// @hexplore 0x00414d30
// src: EXE 0x00414d30
void FUN_00414d30(void)
{
    s32 done = 0;

    if (FUN_00406b50() == 0) {
        if (DAT_004e5fb8 != 2) {
            FUN_00414b90();
        }
        FUN_00406c70(DAT_004eb750);
        FUN_0042ad00();
        DAT_004dbcf8 = -1;
        FUN_00422b50();
        FUN_004235e0();
        FUN_00406990(DAT_0044cac8);
    }
    if (FUN_00406a10() == 0) {
        done = 1;
    }
    if (FUN_00415b40() == 0x1b) {
        done = 1;
        FUN_004069e0();
    }
    FUN_00406b00();
    FUN_00416710(0);
    FUN_00406b20();
    if (done != 0) {
        s32 *buffer = (s32 *)FUN_00416850();
        s32 i;

        for (i = 0; i < 0x12c00; i++) {
            buffer[i] = 0;
        }
        FUN_004168b0();
        FUN_00416710(0);
        if (DAT_004e5fb8 != 2) {
            FUN_00414bc0();
            FUN_00422bb0();
        } else if (FUN_00416b40() == 0) {
            FUN_00416b20();
        }
        FUN_00406c80(DAT_004eb750);
        FUN_004168d0(DAT_004ecaa0);
        DAT_0044e118 = 0;
        DAT_004e5fc4 = 0;
        DAT_004e5fac = 1;
        DAT_004e60c8 = 0;
    }
}
