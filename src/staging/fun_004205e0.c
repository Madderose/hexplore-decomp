#include "hexplore_types.h"
#include <string.h>

extern char DAT_00440090[];
extern char DAT_0044c788[];
extern char DAT_004d5db0[];
extern s32 DAT_0044e128;
extern s32 DAT_0044e12c;

extern s32 FUN_0042b370(char *dst, const char *fmt, ...);
extern void FUN_00417090(char *path);
extern s32 FUN_00401000(char *path, void **pixels, void **palette, s32 *width, s32 *height);
extern void FUN_004168d0(void *palette);
extern void *FUN_00416850(void);
extern void FUN_004168b0(void);
extern void FUN_00416710(s32 flag);
extern void FUN_00415900(void *ptr);

// @hexplore 0x004205e0
// src: EXE 0x004205e0
void FUN_004205e0(void)
{
    void *palette;
    void *pixels;
    s32 width;
    s32 height;
    char path[0x100];
    u8 black_palette[0x300];

    FUN_0042b370(path, DAT_00440090, DAT_0044c788, DAT_004d5db0);
    FUN_00417090(path);
    if (FUN_00401000(path, &pixels, &palette, &width, &height)) {
        void *dst;
        memset(black_palette, 0, sizeof(black_palette));
        FUN_004168d0(black_palette);
        dst = FUN_00416850();
        memcpy(dst, pixels, DAT_0044e12c * DAT_0044e128);
        FUN_004168d0(palette);
        FUN_004168b0();
        FUN_00416710(0);
        FUN_00415900(palette);
        FUN_00415900(pixels);
    }
}
