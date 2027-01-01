#include "hexplore_types.h"

typedef struct Fun0042a940Info {
    u8 unknown_00[0x08];
    s32 field_08;
    s32 field_0c;
    s32 field_10;
} Fun0042a940Info;

extern s32 DAT_004e60c4;
extern s32 DAT_004e5fcc;
extern s32 DAT_004e5fc8;
extern Fun0042a940Info* DAT_004dbcf4;
extern char DAT_004e610c[];
extern u8 DAT_00573a00[];

extern s32 FUN_0042b370(char* dst, const char* fmt, ...);
extern void FUN_004164c0(u8* surface, const char* text, s32 flags, s32 arg3, s32 x, s32 y);
extern s32 FUN_00416d40(void);
extern void FUN_00412d00(s32 arg0);
extern void FUN_004129b0(s32 arg0);

// @hexplore 0x0042a940
// src: EXE 0x0042a940
void FUN_0042a940(s32 arg0)
{
    char text[256];

    if (DAT_004e60c4 != 0) {
        FUN_0042b370(
            text,
            DAT_004e610c,
            DAT_004dbcf4->field_08,
            DAT_004dbcf4->field_0c,
            DAT_004dbcf4->field_10,
            DAT_004e5fc8 >> 4,
            DAT_004e5fcc >> 4);
        FUN_004164c0(DAT_00573a00, text, 0, arg0, 0x1be, 0x46);
    }
    if (FUN_00416d40() != 0) {
        FUN_00412d00(arg0);
    }
    FUN_004129b0(arg0);
}
