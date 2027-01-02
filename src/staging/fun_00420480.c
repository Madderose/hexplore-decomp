#include <string.h>
#include "hexplore_types.h"

typedef struct Rgb {
    u8 red;
    u8 green;
    u8 blue;
} Rgb;

extern s32 DAT_0044e128;
extern s32 DAT_0044e12c;
extern char DAT_00440090[];
extern char DAT_0044c788[];
extern char DAT_004d5da0[];
extern Rgb DAT_004ecaa0[256];
extern Rgb DAT_004ecda0[256];
extern u8 DAT_00485b70[256];

extern void FUN_004168d0(const u8 *rgb);
extern void *FUN_00416850(void);
extern void FUN_004168b0(void);
extern void FUN_00416710(const void *image);
extern s32 FUN_0042b370(char *buffer, const char *format, ...);
extern s32 FUN_00417090(char *path);
extern s32 FUN_00406e40(const char *path, s32 mode);
extern s32 FUN_00406fc0(s32 first, s32 second, s32 third);
extern s32 FUN_00407000(s32 value);

static __inline void build_gray_map(u8 *gray, const Rgb *colors)
{
    s32 i;

    for (i = 0; i < 256; i++) {
        *gray++ = (u8)((((222 * colors[i].red + 707 * colors[i].green + 71 * colors[i].blue) / 1000) / 18 + 1) & 0xf);
    }
}

// @hexplore 0x00420480
// src: EXE 0x00420480
void FUN_00420480(void)
{
    char path[256];
    u8 palette[0x300];
    void *surface;
    s32 file;

    memset(palette, 0, sizeof(palette));
    FUN_004168d0(palette);
    surface = FUN_00416850();
    memset(surface, 0, DAT_0044e12c * DAT_0044e128);
    FUN_004168b0();
    FUN_00416710(0);
    FUN_0042b370(path, DAT_00440090, DAT_0044c788, DAT_004d5da0);
    FUN_00417090(path);
    file = FUN_00406e40(path, 1);
    FUN_00406fc0(file, (s32)DAT_004ecaa0, 0x300);
    FUN_00407000(file);
    memcpy(DAT_004ecda0, DAT_004ecaa0, 0x300);
    build_gray_map(DAT_00485b70, DAT_004ecaa0);
    FUN_004168d0((const u8 *)DAT_004ecaa0);
}
