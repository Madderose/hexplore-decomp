#include "hexplore_types.h"

extern u8 DAT_004eb780[];
extern s32 DAT_004eb77c;
extern u8 DAT_004eb740[];
extern s32 DAT_004e5f5c;
extern s32 DAT_004e5f58;
extern u8 DAT_004dbce8[];
extern u8 DAT_004eb750[];
extern u8 DAT_00574210[];

extern s32 FUN_00416b10(void);
extern void FUN_00421860(s32 arg0, s32 arg1);
extern void FUN_0040a430(void *arg0);
extern void FUN_00412100(void *arg0);
extern void FUN_00422c00(s32 arg0);
extern s32 FUN_004157d0(s32 arg0, s32 arg1);
extern void FUN_00417150(void *arg0, void *arg1);
extern void FUN_00411c50(void *arg0);
extern void FUN_00415d80(void);
extern void FUN_004205e0(void *arg0);
extern s32 FUN_0040a570(void *arg0);
extern s32 FUN_0040a4e0(void *arg0);
extern void FUN_0040a650(s32 arg0, s32 arg1);
extern void FUN_0040c810(void);
extern void FUN_00415ce0(void);
extern void FUN_00415d30(void);
extern void FUN_00414530(void);
extern void FUN_00420130(void *arg0, s32 arg1);
extern void FUN_004089e0(void);
extern void FUN_00409050(void);
extern void FUN_00406b60(void *arg0, void *arg1);
extern void FUN_0040b7e0(void);
extern void FUN_00410e10(void *arg0);
extern void FUN_00425700(void *arg0);
extern void FUN_004112a0(void *arg0);
extern void FUN_00417db0(void);
extern void FUN_004257d0(void *arg0);
extern void FUN_0040c830(void *arg0);
extern void FUN_00415bb0(s32 key_code, s32 slot);
extern void FUN_0040b760(void *arg0);
extern void FUN_0040b770(s32 arg0);
extern void FUN_00420480(void *arg0);
extern void FUN_00420170(void *arg0);

// @hexplore 0x00429620
// src: EXE 0x00429620
void FUN_00429620(void)
{
    s32 start_time;

    start_time = FUN_00416b10();
    FUN_00421860(0, 0x180000);
    FUN_0040a430(DAT_004eb780);
    FUN_00412100(DAT_004eb780);
    FUN_00422c00(0x19000);
    DAT_004eb77c = FUN_004157d0(0x2ee00, 0x8001);
    FUN_00417150(DAT_004eb780, DAT_004eb740);
    FUN_00411c50(DAT_004eb780);
    FUN_00415d80();
    FUN_004205e0(DAT_004eb780);
    DAT_004e5f5c = FUN_0040a570(DAT_004eb780);
    DAT_004e5f58 = FUN_0040a4e0(DAT_004eb780);
    FUN_0040a650(DAT_004e5f58, 5);
    FUN_0040c810();
    FUN_00415ce0();
    FUN_00415d30();
    FUN_00414530();
    FUN_00420130(DAT_004dbce8, 0x6000);
    FUN_004089e0();
    FUN_00409050();
    FUN_00406b60(DAT_004eb750, DAT_004eb780);
    FUN_0040b7e0();
    FUN_00410e10(DAT_004eb780);
    FUN_00425700(DAT_004eb780);
    FUN_004112a0(DAT_004eb780);
    FUN_00417db0();
    FUN_004257d0(DAT_004eb780);
    FUN_0040c830(DAT_004eb780);
    FUN_00415bb0(0x25, 0);
    FUN_00415bb0(0x26, 1);
    FUN_00415bb0(0x27, 2);
    FUN_00415bb0(0x28, 3);
    FUN_00415bb0(0x2d, 4);
    FUN_00415bb0(0x24, 5);
    FUN_00415bb0(0x21, 6);
    FUN_00415bb0(0x2e, 7);
    FUN_00415bb0(0x23, 8);
    FUN_00415bb0(0x22, 9);
    FUN_0040b760(DAT_00574210);
    FUN_0040b770(-10);
    while (FUN_00416b10() < start_time + 1500) {
    }
    FUN_00420480(DAT_004eb780);
    FUN_00420170(DAT_004eb780);
}
