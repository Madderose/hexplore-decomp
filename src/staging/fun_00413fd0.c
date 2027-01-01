#include "hexplore_types.h"

struct Fun00413fd0State {
    u8 reserved_00[0xf8];
    s32 target_id;
};

extern s32 DAT_004e6098;
extern s32 DAT_004e5fb8;
extern s32 DAT_004e5fac;
extern s32 DAT_004dbcf8;
extern struct Fun00413fd0State* DAT_004dbcf4;
extern s32 DAT_004e5db0;
extern s32 DAT_004e5da8;
extern s32 DAT_004e5f60;
extern u8 DAT_004eb750[];
extern u8 DAT_004ecaa0[];

extern void FUN_00414bc0(void);
extern void FUN_00422bb0(void);
extern s32 FUN_0042ac70(s32 arg0, s32 target_id, s32 arg2);
extern s32 FUN_004237b0(void);
extern void FUN_004235e0(void);
extern void FUN_0040a970(void);
extern void FUN_00406c80(void* arg0);
extern void FUN_004168d0(void* arg0);

// @hexplore 0x00413fd0
// src: EXE 0x00413fd0
void FUN_00413fd0(void)
{
    if (!DAT_004e6098 && !DAT_004e5fb8 && DAT_004e5fac != 2) {
        FUN_00414bc0();
        FUN_00422bb0();
        if (DAT_004dbcf8 == -1 && DAT_004dbcf4->target_id != -1) {
            DAT_004dbcf8 = FUN_0042ac70(DAT_004e5da8, DAT_004dbcf4->target_id, DAT_004e5db0);
        }
    }
    if (!DAT_004e5fb8 && DAT_004e5fac != 2) {
        if (!DAT_004e5f60) {
            if (FUN_004237b0()) {
                FUN_004235e0();
            }
        } else {
            if (!FUN_004237b0()) {
                FUN_0040a970();
            }
        }
    }
    FUN_00406c80(DAT_004eb750);
    FUN_004168d0(DAT_004ecaa0);
}
