#include <string.h>
#include "hexplore_types.h"

typedef struct Fun00412bf0Info {
    const char *text;
    s32 second;
    s32 third;
} Fun00412bf0Info;

extern s32 DAT_00574a18;
extern u8 DAT_00573a00[];
extern s32 DAT_00573a08;
extern u8 DAT_004eb750[];
extern char DAT_00440090[];
extern char DAT_0044c788[];
extern char DAT_0044c790[];

extern s32 FUN_0042b370(char *dst, const char *fmt, ...);
extern void FUN_00417090(char *path);
extern void FUN_00401000(char *path, void **out_pixels, void **out_pal, s32 *out_w, s32 *out_h);
extern void FUN_00406c70(void *pal);
extern void FUN_004160a0(s32 handle, s32 id, Fun00412bf0Info *info);
extern void *FUN_00416850(void);
extern void FUN_004164c0(u8 *font, const char *text, s32 flags, void *surface, s32 x, s32 y);
extern void FUN_004168b0(void);
extern void FUN_00416710(s32 arg);
extern void FUN_00415900(void *ptr);

// @hexplore 0x00412bf0
// src: EXE 0x00412bf0
void FUN_00412bf0(s32 show_text)
{
    void *pixels;
    void *palette;
    Fun00412bf0Info info;
    s32 width;
    s32 height;
    char path[256];
    void *surface;

    FUN_0042b370(path, DAT_00440090, DAT_0044c788, DAT_0044c790);
    FUN_00417090(path);
    FUN_00401000(path, &pixels, &palette, &width, &height);
    FUN_00406c70(DAT_004eb750);
    FUN_004160a0(DAT_00574a18, 0x200, &info);
    if (info.text != 0) {
        surface = FUN_00416850();
        if (pixels == 0) {
            memset(surface, 0, 0x4b000);
        } else {
            memcpy(surface, pixels, 0x4b000);
        }
        if (show_text != 0) {
            FUN_004164c0(DAT_00573a00, info.text, 0, surface, DAT_00573a08, 0x1c2);
        }
        FUN_004168b0();
    }
    FUN_00416710(0);
    if (pixels != 0) {
        FUN_00415900(pixels);
    }
    if (palette != 0) {
        FUN_00415900(palette);
    }
}
