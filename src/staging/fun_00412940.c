#include "hexplore_types.h"

typedef struct Fun00412940Info {
    s32 first;
    s32 second;
    s32 third;
} Fun00412940Info;

extern s32 DAT_00574a18;
extern s32 DAT_00573a00;
extern s32 DAT_00573a30;
extern s32 DAT_0044c4f8;
extern s32 DAT_004e5f58;

extern void FUN_004160a0(s32 handle, s32 arg, Fun00412940Info* info);
extern void FUN_00416160(s32* table, s32 first, s32* out_count);
extern s32 FUN_00416b10(void);
extern s32 FUN_0040a650(s32 first, s32 second);

// @hexplore 0x00412940
// src: EXE 0x00412940
void FUN_00412940(s32 arg)
{
    Fun00412940Info info;

    FUN_004160a0(DAT_00574a18, arg, &info);
    if (info.first != 0) {
        DAT_00573a30 = 0;
        FUN_00416160(&DAT_00573a00, info.first, &DAT_00573a30);
        DAT_0044c4f8 = FUN_00416b10();
    }
    FUN_0040a650(DAT_004e5f58, 0x13);
}
