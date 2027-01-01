#include "hexplore_types.h"

extern char DAT_004dbc98[];
extern char DAT_00440118[];
extern char DAT_00440090[];
extern u8 DAT_004d70e8[];

extern void FUN_0042b370(char *dst, const char *format, ...);
extern s32 FUN_00417090(char *path);
extern s32 FUN_00406e40(const char *path, s32 mode);
extern void FUN_00406fc0(s32 handle, void *buffer, s32 size);
extern void FUN_00407000(s32 handle);

// @hexplore 0x004257d0
// src: EXE 0x004257d0
void FUN_004257d0(void)
{
    char path[256];
    s32 handle;

    FUN_0042b370(path, DAT_00440090, DAT_00440118, DAT_004dbc98);
    FUN_00417090(path);
    handle = FUN_00406e40(path, 1);
    FUN_00406fc0(handle, DAT_004d70e8, 0x4b00);
    FUN_00407000(handle);
}
