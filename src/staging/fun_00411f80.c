#include <string.h>
#include "hexplore_types.h"

typedef struct Fun00411f80Info {
    char *text;
    s32 second;
    s32 third;
} Fun00411f80Info;

extern char DAT_0044e1f0[];
extern s32 DAT_00574a18;
extern char DAT_0044c500[][50]; // @sym _DAT_0044c500 0x0044c500

extern s32 FUN_0042b370(char* dst, const char* fmt, const char* dir, const char* prefix, const char* name);
extern void FUN_00417090(const char* path);
extern void FUN_00416000(const char* path, s32* handle, s32 mode);
extern void FUN_004160a0(s32 handle, s32 id, Fun00411f80Info* info);

// @hexplore 0x00411f80
// src: EXE 0x00411f80
void text_load_string_table(void)
{
    char path[256];
    Fun00411f80Info info;

    FUN_0042b370(path, "%s\\%s%s", "COMMON", DAT_0044e1f0, "txt.st1");
    FUN_00417090(path);
    FUN_00416000(path, &DAT_00574a18, 1);
    FUN_004160a0(DAT_00574a18, 0x64, &info);
    strcpy(DAT_0044c500[0], info.text);
    FUN_004160a0(DAT_00574a18, 0x65, &info);
    strcpy(DAT_0044c500[1], info.text);
    FUN_004160a0(DAT_00574a18, 0x66, &info);
    strcpy(DAT_0044c500[2], info.text);
    FUN_004160a0(DAT_00574a18, 0x67, &info);
    strcpy(DAT_0044c500[3], info.text);
    FUN_004160a0(DAT_00574a18, 0x68, &info);
    strcpy(DAT_0044c500[4], info.text);
}
