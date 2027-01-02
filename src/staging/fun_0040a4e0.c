#include "hexplore_types.h"

extern s32 DAT_004400d8;
extern s32 DAT_004400e0;

extern s32 FUN_0042b370(char* dst, const char* fmt, const char* dir, const char* name);
extern void FUN_00417090(const char* path);
extern s32 FUN_004070f0(const char* path, s32* out_size, s32 flags);
extern void FUN_00421cd0(s32 data, s32 size, s32 target);

// @hexplore 0x0040a4e0
// src: EXE 0x0040a4e0
void audio_load_system_samples(void)
{
    char path[256];
    s32 size;

    FUN_0042b370(path, "%s\\%s", "COMMON", "syssmp.bin");
    FUN_00417090(path);
    DAT_004400d8 = FUN_004070f0(path, &size, 0x8002);
    FUN_00421cd0(DAT_004400d8, size, DAT_004400e0);
}
