#include <windows.h> /* Provides MSVC 4.1 symbol-table context for exact cmp tie-break. */
#include "hexplore_types.h"

typedef struct Fun0040bee0Entry {
    s32 field_00;
    s32 field_04;
    u8 pad_08[0x68];
    u32 flags;
    u8 pad_74[0x35c];
} Fun0040bee0Entry;

typedef struct Fun0040bee0Obj {
    u8 pad_00[0x88];
    s32 width;
    s32 height;
    u8 pad_90[0x20];
    f64 target_x;
    f64 target_y;
    u8 pad_c0[0x34];
    s32 field_f4;
} Fun0040bee0Obj;

extern s32 DAT_004e5f74;
extern u32 DAT_004e5fc4;
extern s32 DAT_004e5f70;
extern Fun0040bee0Obj *DAT_004dbcf4;
extern s32 DAT_004e5f58;
extern s32 DAT_004e5fe4;
extern Fun0040bee0Entry DAT_0044e5f4[];
extern s32 DAT_004e5fbc;
extern s32 DAT_004e5fc0;
extern s32 DAT_00440154;
extern s32 DAT_00440158;
extern s32 DAT_0044015c;
extern s32 DAT_00440160;

extern void FUN_004149e0(void);
extern void FUN_0040a650(s32 arg0, s32 arg1);
extern s32 FUN_00419900(Fun0040bee0Obj *obj, s32 arg1, s32 arg2);
extern void FUN_00414a70(s32 idx, s32 x, s32 y);

// @hexplore 0x0040bee0
// src: EXE 0x0040bee0
void FUN_0040bee0(Fun0040bee0Obj *obj)
{
    s32 mx;
    s32 my;
    s32 idx;

    if ((DAT_004e5f74 == 0 && (DAT_004e5fc4 & 8)) || (DAT_004e5fc4 & 2)) {
        idx = FUN_00419900(obj, 8, DAT_004e5fe4);
        if (idx != -1) {
            DAT_0044e5f4[idx].flags &= ~1u;
        }
        my = DAT_004e5fc0;
        if (my >= 0x5b) {
            my = 0x5a;
        }
        mx = DAT_004e5fbc - DAT_00440154;
        my -= DAT_00440158;
        if (mx < 0) {
            mx = 0;
        }
        if (DAT_0044015c <= mx) {
            mx = DAT_0044015c - 1;
        }
        if (my < 0) {
            my = 0;
        }
        if (DAT_00440160 <= my) {
            my = DAT_00440160 - 1;
        }
        mx = (DAT_0044015c - 1) - mx;
        mx = ((mx * obj->width) / DAT_0044015c) * 16;
        my = ((my * obj->height) / DAT_00440160) * 16;
        obj->target_x = (f64)mx;
        obj->target_y = (f64)my;
        return;
    }

    if (DAT_004e5f74 == 0 && (DAT_004e5fc4 & 1)) {
        if (DAT_004e5f70 == 0) {
            if (DAT_004dbcf4->field_f4 != 0) {
                FUN_004149e0();
            } else {
                FUN_0040a650(DAT_004e5f58, 0x0f);
            }
        }
        DAT_004e5fc4 = 0;
        return;
    }

    if (DAT_004e5f74 == 1 && (DAT_004e5fc4 & 1) && DAT_004e5f70 == 0) {
        idx = FUN_00419900(DAT_004dbcf4, 8, DAT_004e5fe4);
        if (idx != -1) {
            FUN_00414a70(
                idx,
                DAT_0044e5f4[idx].field_00 >> 3,
                DAT_0044e5f4[idx].field_04 >> 3);
        }
    }
}
