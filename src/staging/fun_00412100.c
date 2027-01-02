#include "hexplore_types.h"

extern char DAT_0044e1f0[];
extern s32 DAT_004400e0;
extern s32 DAT_0044c4ec;
extern s32 DAT_0044c4e4;

extern s32 FUN_0042b370(char* dst, const char* fmt, const char* dir, const char* prefix, const char* name);
extern void FUN_00417090(const char* path);
extern s32 FUN_004070f0(const char* path, s32* out_size, s32 tag);
extern s32 FUN_00421cd0(s32 data, s32 size, s32 target);

// @hexplore 0x00412100
// src: EXE 0x00412100
void audio_load_voice_samples(void)
{
    char path[256];
    s32 size;

    FUN_0042b370(path, "%s\\%s%s", "COMMON", DAT_0044e1f0, "txtsmp.bin");
    FUN_00417090(path);
    DAT_0044c4ec = FUN_004070f0(path, &size, 0x8002);
    DAT_0044c4e4 = FUN_00421cd0(DAT_0044c4ec, size, DAT_004400e0);
}
