#include "hexplore_types.h"

extern char DAT_004dbc8c[];
extern char DAT_004dbc80[];
extern char DAT_00440118[];
extern char DAT_00440090[];
extern s32 DAT_004d70e0;
extern s32 DAT_004d70e4;

extern void FUN_0042b370(char *dst, const char *format, ...);
extern s32 FUN_00417090(char *path);
extern s32 FUN_00420dd0(char *path);
extern s32 FUN_00411760(char *path);

// @hexplore 0x00425700
// src: EXE 0x00425700
void FUN_00425700(void)
{
    char path[256];

    FUN_0042b370(path, DAT_00440090, DAT_00440118, DAT_004dbc8c);
    FUN_00417090(path);
    DAT_004d70e0 = FUN_00420dd0(path);
    FUN_0042b370(path, DAT_00440090, DAT_00440118, DAT_004dbc80);
    FUN_00417090(path);
    DAT_004d70e4 = FUN_00411760(path);
}
