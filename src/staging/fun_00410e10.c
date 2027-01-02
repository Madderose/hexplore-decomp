#include "hexplore_types.h"

extern void FUN_00410e60(void);
extern void FUN_0042b370(char *dst, const char *fmt, ...);
extern void FUN_00417090(const char *path);
extern s32 FUN_00411760(const char *path);

extern s32 DAT_0044b118;

// @hexplore 0x00410e10
// src: EXE 0x00410e10
void ui_load_icon_anims(void)
{
    char path[256];

    FUN_00410e60();
    FUN_0042b370(path, "%s\\%s", "COMMON", "ianm0.vb1");
    FUN_00417090(path);
    DAT_0044b118 = FUN_00411760(path);
}
