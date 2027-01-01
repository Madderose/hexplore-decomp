#include <string.h>
#include "hexplore_types.h"

extern s32 DAT_0044cbc8;
extern char DAT_0044cbd0[10][32];
extern s32 DAT_004e60bc;
extern s32 DAT_004e60c0;
extern s32 DAT_004e60c4;
extern s32 DAT_004e5f58;

extern char *FUN_0042ba60(const char *haystack, const char *needle);
extern s32 FUN_0042b9b0(const char *str);
extern void FUN_0040a650(s32 arg0, s32 arg1);
extern void FUN_0041e180(s32 arg0, s32 arg1);
extern void FUN_00415370(s32 arg0, s32 arg1);

// @hexplore 0x004151a0
// src: EXE 0x004151a0
void FUN_004151a0(const char *cmd)
{
    s32 i;
    s32 found;
    char *match;
    char *p;
    s32 val;

    if (DAT_0044cbc8 == 0) {
        DAT_0044cbc8 = 1;
        for (i = 0; i < 10; i++) {
            for (p = DAT_0044cbd0[i]; *p != '\0'; p++) {
                *p ^= (char)0xa5;
            }
        }
    }

    found = -1;
    for (i = 0; i < 10; i++) {
        match = FUN_0042ba60(cmd, DAT_0044cbd0[i]);
        if (match != NULL && cmd[0] != '\0') {
            found = i;
            break;
        }
    }

    switch (found) {
    case 0:
        DAT_004e60bc ^= 1;
        FUN_0040a650(DAT_004e5f58, 0x1d);
        break;
    case 1:
        DAT_004e60c0 ^= 1;
        break;
    case 2:
        FUN_0041e180(0, 0);
        break;
    case 3:
        FUN_0041e180(1, 0);
        break;
    case 4:
        FUN_0041e180(2, 0);
        break;
    case 5:
        FUN_0041e180(3, 0);
        break;
    case 6:
        match = match + strlen(DAT_0044cbd0[found]);
        val = FUN_0042b9b0(match);
        if (val > 0) {
            FUN_0041e180(4, val);
        } else {
            found = -1;
        }
        break;
    case 7:
        FUN_0041e180(5, 0);
        break;
    case 8:
        match = match + strlen(DAT_0044cbd0[found]);
        val = FUN_0042b9b0(match);
        FUN_00415370(val / 100, val % 100);
        break;
    case 9:
        DAT_004e60c4 ^= 1;
        break;
    }

    if (found != -1) {
        FUN_0040a650(DAT_004e5f58, 0x1d);
    }
}
