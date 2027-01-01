/* windows.h and stdio.h affect register allocation in the second palette loop. */
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "hexplore_types.h"

extern char DAT_00440090[];
extern char DAT_0044c788[];
extern char DAT_004d5d74[];
extern char DAT_004d5d84[];
extern char DAT_004d5d90[];
extern u8 DAT_00473130[0x10000];
extern u8 DAT_00483170[0x2a00];
extern u8 DAT_00485c70[0x100];
extern u8 DAT_00485d70[0x40000];
extern u8 DAT_004ecaa0[0x300];
extern u32 DAT_004ed0a0[0x300];
extern u32 DAT_004f00a0[0x300];
extern s32 FUN_0042b370(char* dst, const char* fmt, ...);
extern void FUN_00417090(char* path);
extern s32 FUN_00406e40(const char* path, s32 mode);
extern void FUN_00406fc0(s32 handle, void* buffer, s32 size);
extern void FUN_00407000(s32 handle);

// @hexplore 0x00420170
// src: EXE 0x00420170
void FUN_00420170(void)
{
    char path[0x100];
    s32 handle;
    s32 i;
    u8* source;
    u32* dest;

    FUN_0042b370(path, DAT_00440090, DAT_0044c788, DAT_004d5d90);
    FUN_00417090(path);
    handle = FUN_00406e40(path, 1);
    FUN_00406fc0(handle, DAT_00473130, 0x10000);
    FUN_00407000(handle);

    FUN_0042b370(path, DAT_00440090, DAT_0044c788, DAT_004d5d84);
    FUN_00417090(path);
    handle = FUN_00406e40(path, 1);
    FUN_00406fc0(handle, DAT_00483170, 0x2a00);
    FUN_00407000(handle);

    FUN_0042b370(path, DAT_00440090, DAT_0044c788, DAT_004d5d74);
    FUN_00417090(path);
    handle = FUN_00406e40(path, 1);
    FUN_00406fc0(handle, DAT_00485d70, 0x40000);
    FUN_00407000(handle);

    dest = DAT_004ed0a0;
    source = DAT_004ecaa0;
    for (i = 0; i < 256; i++) {
        *dest++ = *source++ >> 2;
        *dest++ = *source++ >> 2;
        *dest++ = *source++ >> 2;
    }
    dest = DAT_004f00a0;
    source = DAT_004ecaa0;
    for (i = 0; i < 256; i++) {
        *dest++ = (*source++ >> 2) << 6;
        *dest++ = (*source++ >> 2) << 6;
        *dest++ = (*source++ >> 2) << 6;
    }
    memset(DAT_00485c70, 0xff, sizeof(DAT_00485c70));
}
