#include "hexplore_types.h"

extern char DAT_00440090[];
extern char DAT_00440118[];
extern char DAT_00446004[];
extern char DAT_00445ff4[];
extern char DAT_00445fe8[];
extern void *DAT_00445f68;
extern u8 DAT_004401a8[];
extern s32 DAT_004400e0;
extern void *DAT_00445fe0;
extern s32 DAT_00445fdc;

extern s32 FUN_0042b370(char *dst, const char *fmt, ...);
extern void FUN_00417090(char *path);
extern void *FUN_00411760(char *path);
extern s32 FUN_00406e40(char *path, s32 mode);
extern void FUN_00406fc0(s32 handle, void *buf, s32 size);
extern void FUN_00407000(s32 handle);
extern void *FUN_004070f0(char *path, s32 *size, s32 flags);
extern s32 FUN_00421cd0(void *data, s32 size, s32 arg);

// @hexplore 0x0040c830
// src: EXE 0x0040c830
void FUN_0040c830(void)
{
    s32 size;
    char path[0x100];
    s32 file;

    FUN_0042b370(path, DAT_00440090, DAT_00440118, DAT_00446004);
    FUN_00417090(path);
    DAT_00445f68 = FUN_00411760(path);

    FUN_0042b370(path, DAT_00440090, DAT_00440118, DAT_00445ff4);
    FUN_00417090(path);
    file = FUN_00406e40(path, 1);
    FUN_00406fc0(file, DAT_004401a8, 0x5dc0);
    FUN_00407000(file);

    FUN_0042b370(path, DAT_00440090, DAT_00440118, DAT_00445fe8);
    FUN_00417090(path);
    DAT_00445fe0 = FUN_004070f0(path, &size, 0x8002);
    DAT_00445fdc = FUN_00421cd0(DAT_00445fe0, size, DAT_004400e0);
}
