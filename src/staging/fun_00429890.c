#include "hexplore_types.h"
#include <string.h>

struct Fun00429890Vec3 {
    s32 x;
    s32 y;
    s32 z;
};

struct Fun00429890Entry {
    u8 reserved_00[0x04];
    s32 state;
    u8 reserved_08[0x0c];
    s32 field_14;
    u8 reserved_18[0xb8];
    struct Fun00429890Vec3 field_d0;
    u8 reserved_dc[0x18];
    s32 field_f4;
    s32 field_f8;
    u8 reserved_fc[0x0c];
};

extern s32 DAT_0044e118;
extern s32 DAT_0044e11c;
extern s32 DAT_0044e120;
extern s32 DAT_0044e158;
extern struct Fun00429890Vec3 DAT_004dbce8;
extern struct Fun00429890Entry *DAT_004dbcf4;
extern s32 DAT_004dbcf8;
extern struct Fun00429890Entry DAT_004dbd00[];
extern s32 DAT_004ddf08;
extern s32 DAT_004e5da8;
extern s32 DAT_004e5db0;
extern s32 DAT_004e5f6c;
extern s32 DAT_004e5f70;
extern s32 DAT_004e5f74;
extern s32 DAT_004e5fac;
extern s32 DAT_004e5fc4;
extern s32 DAT_004e5fc8;
extern s32 DAT_004e5fcc;
extern s32 DAT_004e5fd0;
extern s32 DAT_004e5fd4;
extern s32 DAT_004e5fd8;
extern s32 DAT_004e60dc;
extern u8 DAT_004eb750[];
extern void *DAT_004eb77c;
extern u8 DAT_004eb780[];
extern s32 DAT_004eb788;

extern void FUN_00406dc0(void *arg0, s32 arg1);
extern void FUN_004098d0(struct Fun00429890Entry *entry);
extern void FUN_0040b810(struct Fun00429890Entry *entry, s32 arg1);
extern void FUN_0040c0a0(struct Fun00429890Entry *entry);
extern void FUN_0040c1f0(struct Fun00429890Entry *entry, s32 arg1, s32 arg2);
extern u8 *FUN_00416850(void);
extern void FUN_004168b0(void);
extern s32 FUN_00416b10(void);
extern s32 FUN_00416d70(void);
extern s32 FUN_00419960(struct Fun00429890Entry *entry);
extern void FUN_00423cf0(struct Fun00429890Entry *entry);
extern void FUN_004251b0(void *arg0, struct Fun00429890Entry *entry);
extern void FUN_00429820(struct Fun00429890Entry *entry);
extern s32 FUN_0042ac70(s32 arg0, s32 arg1, s32 arg2);
extern void FUN_0042ad00(void);

// @hexplore 0x00429890
// src: EXE 0x00429890
void FUN_00429890(s32 index)
{
    struct Fun00429890Entry *entry;
    s32 i;

    DAT_004e5fc4 = 0;
    memcpy(DAT_004eb77c, FUN_00416850() + 0xe100, 0x2ee00);
    FUN_004168b0();
    FUN_004098d0(DAT_004dbcf4);
    entry = DAT_004dbd00;
    for (i = 0; i < DAT_004ddf08; i++) {
        if (entry->state == 2 && FUN_00419960(entry) == 0) {
            FUN_00429820(entry);
        }
        entry++;
    }
    entry = &DAT_004dbd00[index];
    if (entry->state != 2) {
        FUN_004251b0(DAT_004eb780, entry);
    }
    entry->field_d0 = DAT_004dbce8;
    FUN_00423cf0(entry);
    FUN_00406dc0(DAT_004eb750, entry->field_14);
    FUN_0040b810(entry, 1);
    entry->state = 2;
    DAT_004dbcf4 = entry;
    DAT_004eb788 = index;
    DAT_004e5fc4 = 0;
    DAT_0044e118 = 0;
    DAT_0044e11c = 0;
    DAT_0044e120 = 0;
    DAT_004e5fc8 = 0;
    DAT_004e5fcc = 0;
    DAT_004e5fd0 = entry->field_14;
    DAT_004e5fd4 = 0;
    DAT_004e5fd8 = 0;
    DAT_0044e158 = 0;
    DAT_004e60dc = -1;
    if (FUN_00416d70() != 0) {
        DAT_004e5f6c = FUN_00416b10();
        DAT_004e5f70 = 1;
    }
    if (DAT_004e5f74 == 1) {
        if (DAT_004dbcf4->field_f4 != 0) {
            FUN_0040c0a0(DAT_004dbcf4);
        } else {
            FUN_0040c1f0(DAT_004dbcf4, 0, 0);
            DAT_004e5f74 = 0;
        }
    }
    FUN_0042ad00();
    if (DAT_004e5fac == 1) {
        DAT_004dbcf8 = -1;
        if (entry->field_f8 != -1) {
            DAT_004dbcf8 = FUN_0042ac70(DAT_004e5da8, entry->field_f8, DAT_004e5db0);
        }
    }
}
