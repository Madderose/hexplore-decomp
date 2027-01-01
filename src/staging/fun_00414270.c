#include <string.h>
#include "hexplore_types.h"

struct Fun00414270Slot {
    char name[22];
};

extern char DAT_004e5ffe[];
extern char DAT_005739e0[];
extern s32 DAT_0044c7a0;
extern struct Fun00414270Slot DAT_00573930[];
extern char DAT_004eb98c[];
extern u8 DAT_0044c8c8[];

extern void FUN_004151a0(char* name);
extern s32 FUN_0042b370(char* out, const char* fmt, ...);
extern void FUN_00424700(char* path, char* name);
extern void FUN_0040aa20(s32 flag);
extern void FUN_00412940(s32 value);
extern void FUN_0040b780(void* ctx, s32 slot, char* name);

// @hexplore 0x00414270
// src: EXE 0x00414270
void FUN_00414270(s32 mode)
{
    char path[256];

    path[0] = '\0';
    if (mode & 0x100) {
        if ((mode ^ 0x100) == 1 && DAT_004e5ffe[0] != '\0') {
            FUN_004151a0(DAT_004e5ffe);
        }
        return;
    }
    if (mode == 1) {
        strcpy(DAT_00573930[DAT_0044c7a0].name, DAT_005739e0);
        FUN_0042b370(path, "%s\\%s%d%s", DAT_004eb98c, "game", DAT_0044c7a0, ".SAV");
        FUN_00424700(path, DAT_00573930[DAT_0044c7a0].name);
        FUN_0040aa20(0);
        FUN_00412940(0x4b8);
    }
    FUN_0040b780(DAT_0044c8c8, DAT_0044c7a0, DAT_00573930[DAT_0044c7a0].name);
}
