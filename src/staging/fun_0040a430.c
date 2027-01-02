#include "hexplore_types.h"

extern void FUN_0042b370(char* dst, const char* fmt, ...);
extern void FUN_00417090(char* path);
extern s32 FUN_00421b30(char* path);

extern char DAT_0044e1f0[];
extern s32 DAT_004400e0;
extern s32 DAT_004400e4;

// @hexplore 0x0040a430
// src: EXE 0x0040a430
void audio_load_sound_banks(void)
{
    char path[256];

    FUN_0042b370(path, "%s\\%s\\%s", "SAMPLE", DAT_0044e1f0, "smpbank.sbk");
    FUN_00417090(path);
    DAT_004400e0 = FUN_00421b30(path);
    FUN_0042b370(path, "%s\\%s\\%s", "SAMPLE", DAT_0044e1f0, "musbank.sbk");
    FUN_00417090(path);
    DAT_004400e4 = FUN_00421b30(path);
}
