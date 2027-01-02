#include "hexplore_types.h"

extern void FUN_0042b370(char *dst, const char *fmt, ...);
extern void FUN_00417090(const char *path);

extern char DAT_0044cac8[];
extern char DAT_0044e1f0[];
extern s32 DAT_004e5fac;

// @hexplore 0x00414c80
// src: EXE 0x00414c80
void video_set_smk_path(s32 kind, s32 first_number, s32 second_number)
{
    switch (kind) {
    case 0:
        FUN_0042b370(DAT_0044cac8, "%s\\%s\\%s\\%s%01d%s%02d%s", "SAMPLE", DAT_0044e1f0,
                     "video", "E", first_number, "L", second_number, ".SMK");
        FUN_00417090(DAT_0044cac8);
        DAT_004e5fac = 2;
        break;
    case 1:
        FUN_0042b370(DAT_0044cac8, "%s\\%s\\%s\\%s%s", "SAMPLE", DAT_0044e1f0,
                     "video", "intro", ".SMK");
        FUN_00417090(DAT_0044cac8);
        DAT_004e5fac = 2;
        break;
    default:
        DAT_0044cac8[0] = 0;
        break;
    }
}
