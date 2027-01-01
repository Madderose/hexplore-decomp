#include "hexplore_types.h"

extern char DAT_00440090[];
extern char DAT_00440118[];
extern char DAT_0044ba9c[];
extern char DAT_0044baa8[];
extern s32 DAT_0044ba88;
extern s32 DAT_0044ba8c;
extern void FUN_0042b370(char *dst, const char *format, ...);
extern s32 FUN_00417090(char *path);
extern s32 FUN_00420dd0(char *path);

// @hexplore 0x004112a0
// src: EXE 0x004112a0
void FUN_004112a0(void)
{
    char path[256];

    FUN_0042b370(path, DAT_00440090, DAT_00440118, DAT_0044baa8);
    FUN_00417090(path);
    DAT_0044ba88 = FUN_00420dd0(path);
    FUN_0042b370(path, DAT_00440090, DAT_00440118, DAT_0044ba9c);
    FUN_00417090(path);
    DAT_0044ba8c = FUN_00420dd0(path);
}
