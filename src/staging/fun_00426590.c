#include "hexplore_types.h"

typedef struct Fun00426590Group {
    u8 reserved_00[0xf8];
    s32 object_id;
    u8 reserved_fc[0x08];
} Fun00426590Group;

typedef struct Fun00426590Unit {
    u32 flags;
    u8 reserved_004[0x3cc];
} Fun00426590Unit;

extern void FUN_00406c80(u8 *target);
extern void FUN_00406e10(u8 *fields, s32 value);
extern void FUN_00406e20(u8 *state);
extern s32 FUN_0040a9f0(void);
extern void FUN_0040a970(void);
extern s32 FUN_0040ab10(void);
extern void FUN_0040b2a0(void);
extern void FUN_0040ea00(Fun00426590Group *groups, Fun00426590Group *current);
extern void FUN_00413a80(s32 mode);
extern void FUN_00414270(s32 mode);
extern void FUN_00414bd0(void);
extern void FUN_00414c80(s32 kind, s32 first_number, s32 second_number);
extern void FUN_00414d30(void);
extern void FUN_00414e40(void);
extern s32 FUN_00415e70(void);
extern void FUN_00416710(const void *image);
extern s32 FUN_004169e0(s32 show);
extern s32 FUN_00416b10(void);
extern s32 FUN_00416bb0(void);
extern s32 FUN_00416d40(void);
extern void FUN_00416dd0(void);
extern void FUN_0041e450(s32 *context);
extern s32 FUN_004206c0(void);
extern void FUN_00420f90(void);
extern void FUN_00422860(void);
extern void FUN_00423360(void);
extern void FUN_00426a70(void);
extern void FUN_00427290(void);
extern void FUN_004279f0(Fun00426590Group *current);
extern void FUN_00429620(void);
extern s32 FUN_0042ac70(s32 first, s32 second, s32 third);
extern void FUN_0042ad50(void);

extern s32 DAT_0044e110;
extern s32 DAT_0044e114;
extern s32 DAT_0044e118;
extern s32 DAT_0044e11c;
extern u32 DAT_0044e120;
extern Fun00426590Unit DAT_0044e400[4];
extern u32 DAT_004dbcbc;
extern u32 DAT_004dbcc0;
extern u32 DAT_004dbcc4;
extern u32 DAT_004dbcc8;
extern Fun00426590Group *DAT_004dbcf4;
extern s32 DAT_004dbcf8;
extern Fun00426590Group DAT_004dbd00[];
extern s32 DAT_004e5da8;
extern s32 DAT_004e5db0;
extern s32 DAT_004e5fa8;
extern s32 DAT_004e5fac;
extern u32 DAT_004e5fb0;
extern s32 DAT_004e5fb4;
extern s32 DAT_004e5fb8;
extern s32 DAT_004e5fbc;
extern s32 DAT_004e5fc0;
extern u32 DAT_004e5fc4;
extern s32 DAT_004e5fc8;
extern s32 DAT_004e5fcc;
extern s32 DAT_004e5fd0;
extern s32 DAT_004e5fd4;
extern s32 DAT_004e5fd8;
extern s32 DAT_004e5fdc;
extern s32 DAT_004e5ff4;
extern s32 DAT_004e607c;
extern u32 DAT_004e6098;
extern s32 DAT_004e60b4;
extern s32 DAT_004e60b8;
extern s32 DAT_004e60c8;
extern s32 DAT_004e60dc;
extern s32 DAT_004e60e0;
extern u8 DAT_004eb750[];
extern s32 DAT_004eb780;
extern s32 DAT_00574240;

static __inline void clear_input(void)
{
    DAT_004e5fc4 = 0;
    DAT_004e5fbc = 0;
    DAT_004e5fc0 = 0;
    DAT_004e5fc8 = 0;
    DAT_004e5fcc = 0;
    DAT_004e5fd0 = 0;
    DAT_0044e120 = 0;
    DAT_004e60c8 = 0;
    DAT_004e60dc = -1;
}

// @hexplore 0x00426590
// src: EXE 0x00426590
s32 FUN_00426590(void)
{
    s32 code;
    s32 i;

    if (DAT_004e5fa8) {
        return 0;
    }
    if (DAT_004e60e0 == -1) {
        FUN_004169e0(0);
        DAT_004e60e0 = 0;
    }
    if (DAT_004e60e0 == 0) {
        if (FUN_004206c0() == 1) {
            return 1;
        }
        DAT_004e5fac = 1;
        DAT_004dbcf4 = DAT_004dbd00;
        DAT_004e6098 = 0;
        DAT_004e5ff4 = 0;
        FUN_00429620();
        FUN_00414c80(1, 0, 0);
        DAT_004e5fb8 = 2;
        DAT_004e60e0 = 1;
        return 1;
    }
    if (DAT_004e5fac != 1) {
        if (DAT_004e5fac == 2) {
            FUN_00414d30();
            return 1;
        }
        if (DAT_004e5fac == 3) {
            FUN_00414e40();
            return 1;
        }
    } else {
        FUN_00406c80(DAT_004eb750);
    }
    if (DAT_004e5fb8 == 0 && FUN_0040a9f0()) {
        if (DAT_004dbcf8 == -1 && DAT_004dbcf4->object_id != -1) {
            DAT_004dbcf8 = FUN_0042ac70(DAT_004e5da8, DAT_004dbcf4->object_id, DAT_004e5db0);
        }
        FUN_0040a970();
    }
    if (DAT_004e5fb0 & 1) {
        if (DAT_004dbcc0 == 0) {
            DAT_004dbcbc = FUN_00416b10();
        }
        if (++DAT_004dbcc0 == 21) {
            DAT_004dbcc8 = FUN_00416b10() - DAT_004dbcbc;
            DAT_004dbcc0 = 0;
            DAT_004dbcc4 = 20000 / DAT_004dbcc8;
        }
    }
    code = FUN_00415e70();
    switch (code) {
    case 0:
        if (!FUN_0040ab10()) {
            if (DAT_004e5fb8) {
                FUN_00413a80(1);
            }
            DAT_004e5fb4 = 0;
        } else {
            DAT_004e5fb4 = 1;
            clear_input();
        }
        break;
    case 1:
    case 2:
        if (DAT_004e607c == 1) {
            DAT_004e607c = 0;
            code |= 0x100;
        }
        FUN_00414270(code);
        break;
    }
    DAT_004e5fb0 = FUN_00416bb0();
    if (DAT_004e5fb0 == 2) {
        DAT_004e60b4++;
    }
    if (DAT_004e5fb0 == 1) {
        DAT_004e60b8++;
    }
    FUN_00416dd0();
    if (DAT_004e5fb0 & 2) {
        if ((DAT_004e6098 & 1) || !DAT_004e6098) {
            DAT_00574240 = 0;
        }
        if (!DAT_004e5fb8) {
            DAT_004e5fb8 = 1;
            for (i = 0; i < 4; i++) {
                if (DAT_0044e400[i].flags && !(DAT_0044e400[i].flags & 0x1000)) {
                    DAT_004e5fb8 = 0;
                }
            }
        }
    }
    if (!DAT_004e5fb4) {
        DAT_004e5fc4 = DAT_0044e118;
        DAT_004e5fbc = DAT_0044e110;
        DAT_004e5fc0 = DAT_0044e114;
        DAT_004e5fc8 = DAT_004e5fd4;
        DAT_004e5fcc = DAT_004e5fd8;
        DAT_004e5fd0 = DAT_004e5fdc;
        FUN_00427290();
        DAT_0044e11c = 0;
        FUN_00426a70();
    } else {
        clear_input();
        if (DAT_004e6098 & 6) {
            FUN_00426a70();
        }
    }
    FUN_00414bd0();
    if (DAT_004e5fb8) {
        clear_input();
        DAT_0044e118 = 0;
        FUN_00406e10(DAT_004eb750, 0);
        FUN_00406e20(DAT_004eb750);
        FUN_0040b2a0();
        FUN_00416710(0);
        return 1;
    }
    if (DAT_004e5fb0 & 2) {
        FUN_0040ea00(DAT_004dbd00, DAT_004dbcf4);
    }
    FUN_00422860();
    FUN_0042ad50();
    FUN_00423360();
    FUN_004279f0(DAT_004dbcf4);
    if (DAT_004e5fb0 & 1) {
        if (!DAT_004e5fb4 && !FUN_00416d40()) {
            FUN_00420f90();
        } else {
            FUN_00406e10(DAT_004eb750, 0);
            FUN_0040b2a0();
        }
        if (DAT_004e5fac == 1) {
            FUN_00416710(0);
        }
        FUN_0041e450(&DAT_004eb780);
    }
    FUN_00422860();
    FUN_0042ad50();
    if (DAT_004e5fb4 == 1 || (DAT_004e6098 & 9) || !DAT_004e6098) {
        if (!DAT_004e5fc4 || FUN_00416d40()) {
            DAT_0044e118 &= ~3;
        }
        if (!(DAT_0044e118 & 8)) {
            DAT_004e5fc4 &= ~8;
        }
        DAT_0044e120 &= ~2;
        if (DAT_004e5fb0 & 2) {
            DAT_004e60c8 = 0;
            DAT_004e60dc = -1;
        }
    }
    return 1;
}
