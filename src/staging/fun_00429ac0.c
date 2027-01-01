#include <string.h>
#include "hexplore_types.h"

extern s32 DAT_004e5fac;
extern s32 DAT_0044e128;
extern s32 DAT_0044e12c;
extern s32 DAT_004e5fb8;
extern u8 DAT_004eb750[];
extern u8 DAT_004dbce8[];
extern s32 DAT_004e5f58;
extern s32 DAT_004e5f5c;
extern s32 DAT_004eb77c;

extern void FUN_004069e0(void);
extern void *FUN_00416850(void);
extern void FUN_004168b0(void);
extern void FUN_00416710(s32 arg0);
extern void FUN_00414bd0(void);
extern void FUN_0040c930(void);
extern void FUN_00411330(void);
extern void FUN_00425790(void);
extern void FUN_00410e80(void);
extern void FUN_00417ec0(void);
extern void FUN_00421550(void);
extern void FUN_00406c70(void *arg0);
extern void FUN_00406c20(void *arg0);
extern void FUN_00425360(void);
extern void FUN_00420160(void *arg0);
extern void FUN_0040b800(void);
extern void FUN_0040a550(s32 arg0);
extern void FUN_0040a9d0(void);
extern void FUN_0040a5e0(s32 arg0);
extern void FUN_0040a4c0(void);
extern void FUN_00422cb0(void);
extern void FUN_00421a90(void);
extern void FUN_00412180(void);
extern void FUN_00411f30(void);
extern void FUN_00415900(s32 arg0);

// @hexplore 0x00429ac0
// src: EXE 0x00429ac0
void FUN_00429ac0(void)
{
    void *surface;

    if (DAT_004e5fac == 2) {
        FUN_004069e0();
    }
    surface = FUN_00416850();
    memset(surface, 0, DAT_0044e12c * DAT_0044e128);
    FUN_004168b0();
    FUN_00416710(0);
    DAT_004e5fb8 = 0;
    FUN_00414bd0();
    FUN_0040c930();
    FUN_00411330();
    FUN_00425790();
    FUN_00410e80();
    FUN_00417ec0();
    FUN_00421550();
    FUN_00406c70(DAT_004eb750);
    FUN_00406c20(DAT_004eb750);
    FUN_00425360();
    FUN_00420160(DAT_004dbce8);
    FUN_0040b800();
    FUN_0040a550(DAT_004e5f58);
    FUN_0040a9d0();
    FUN_0040a5e0(DAT_004e5f5c);
    FUN_0040a4c0();
    FUN_00422cb0();
    FUN_00421a90();
    FUN_00412180();
    FUN_00411f30();
    FUN_00415900(DAT_004eb77c);
}
