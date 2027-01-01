#include <string.h>

#include "hexplore_types.h"

extern char DAT_00440090[];
extern char DAT_0044c788[];
extern s32 DAT_0044e128;
extern s32 DAT_0044e12c;
extern s32 DAT_004d5d70;
extern u8 *DAT_004ea3d0;
extern s32 DAT_004ea3d4;

extern s32 FUN_00416b10(void);
extern s32 FUN_00415b40(void);
extern void FUN_00416710(s32 image);
extern int FUN_0042b370(char *buffer, const char *format, ...);
extern s32 FUN_00417090(char *path);
extern s32 FUN_00401000(char *path, u8 **pixels, u8 **palette, s32 *width, s32 *height);
extern s32 FUN_00406e40(const char *path, s32 mode);
extern void FUN_004168d0(const u8 *rgb);
extern u8 *FUN_00416850(void);
extern void FUN_004168b0(void);
extern void FUN_00415900(void *ptr);

// @hexplore 0x004206c0
// src: EXE 0x004206c0
s32 FUN_004206c0(void)
{
    u8 *pixels;
    u8 *screen;
    s32 height;
    s32 width;
    char path[0x100];
    u8 palette[0x300];
    s32 now;
    s32 key;
    s32 scale;
    s32 i;
    u8 *source;
    u8 *target;

    now = FUN_00416b10();
    key = FUN_00415b40();

    if (DAT_004d5d70 == 0) {
        DAT_004ea3d4 = now;
        DAT_004d5d70 = 1;
        return 1;
    }
    if (DAT_004d5d70 == 1) {
        if (now - DAT_004ea3d4 > 1000) {
            DAT_004d5d70 = 2;
            DAT_004ea3d4 = now;
        }
        FUN_00416710(0);
        return 1;
    }
    if (DAT_004d5d70 == 2) {
        FUN_0042b370(path, DAT_00440090, DAT_0044c788, "ocean.pcx");
        FUN_00417090(path);
        if (!FUN_00401000(path, &pixels, &DAT_004ea3d0, &width, &height)) {
            FUN_00406e40(path, 1);
        }
        memset(palette, 0, sizeof(palette));
        FUN_004168d0(palette);
        screen = FUN_00416850();
        memcpy(screen, pixels, DAT_0044e128 * DAT_0044e12c);
        FUN_004168b0();
        FUN_00416710(0);
        FUN_00415900(pixels);
        DAT_004d5d70 = 3;
        DAT_004ea3d4 = now;
        return 1;
    }
    if (DAT_004d5d70 == 3) {
        if (key == 0x1b) {
            DAT_004d5d70 = 6;
            return 1;
        }
        scale = ((now - DAT_004ea3d4) << 8) / 1000;
        if (scale > 0x100) {
            scale = 0x100;
            DAT_004ea3d4 = now;
            DAT_004d5d70 = 4;
        }
        source = DAT_004ea3d0;
        target = palette;
        for (i = 0; i < 0x300; i++) {
            *target++ = (u8)((*source++ * scale) >> 8);
        }
        FUN_004168d0(palette);
        FUN_00416710(0);
        return 1;
    }
    if (DAT_004d5d70 == 4) {
        if (key == 0x1b) {
            DAT_004d5d70 = 6;
            return 1;
        }
        if (now - DAT_004ea3d4 > 1000) {
            DAT_004d5d70 = 5;
            DAT_004ea3d4 = now;
        }
        FUN_00416710(0);
        return 1;
    }
    if (DAT_004d5d70 == 5) {
        if (key == 0x1b) {
            DAT_004d5d70 = 6;
            return 1;
        }
        scale = ((now - DAT_004ea3d4) << 8) / 1000;
        if (scale > 0x100) {
            scale = 0x100;
            DAT_004ea3d4 = now;
            DAT_004d5d70 = 6;
        }
        scale = 0x100 - scale;
        source = DAT_004ea3d0;
        target = palette;
        for (i = 0; i < 0x300; i++) {
            *target++ = (u8)((*source++ * scale) >> 8);
        }
        FUN_004168d0(palette);
        FUN_00416710(0);
        return 1;
    }
    if (DAT_004d5d70 == 6) {
        FUN_00415900(DAT_004ea3d0);
        FUN_0042b370(path, DAT_00440090, DAT_0044c788, "helio.pcx");
        FUN_00417090(path);
        if (!FUN_00401000(path, &pixels, &DAT_004ea3d0, &width, &height)) {
            FUN_00406e40(path, 1);
        }
        memset(palette, 0, sizeof(palette));
        FUN_004168d0(palette);
        screen = FUN_00416850();
        memcpy(screen, pixels, DAT_0044e128 * DAT_0044e12c);
        FUN_004168b0();
        FUN_00416710(0);
        FUN_00415900(pixels);
        DAT_004d5d70 = 7;
        DAT_004ea3d4 = now;
        return 1;
    }
    if (DAT_004d5d70 == 7) {
        if (key == 0x1b) {
            DAT_004d5d70 = 10;
            return 1;
        }
        scale = ((now - DAT_004ea3d4) << 8) / 1000;
        if (scale > 0x100) {
            scale = 0x100;
            DAT_004ea3d4 = now;
            DAT_004d5d70 = 8;
        }
        source = DAT_004ea3d0;
        screen = palette;
        for (i = 0x300; i != 0; i--) {
            *screen++ = (u8)((*source++ * scale) >> 8);
        }
        FUN_004168d0(palette);
        FUN_00416710(0);
        return 1;
    }
    if (DAT_004d5d70 == 8) {
        if (key == 0x1b) {
            DAT_004d5d70 = 10;
            return 1;
        }
        if (now - DAT_004ea3d4 > 1000) {
            DAT_004d5d70 = 9;
            DAT_004ea3d4 = now;
        }
        FUN_00416710(0);
        return 1;
    }
    if (DAT_004d5d70 == 9) {
        if (key == 0x1b) {
            DAT_004d5d70 = 10;
            return 1;
        }
        scale = ((now - DAT_004ea3d4) << 8) / 1000;
        if (scale > 0x100) {
            scale = 0x100;
            DAT_004ea3d4 = now;
            DAT_004d5d70 = 10;
        }
        scale = 0x100 - scale;
        source = DAT_004ea3d0;
        target = palette;
        for (i = 0; i < 0x300; i++) {
            *target++ = (u8)((*source++ * scale) >> 8);
        }
        FUN_004168d0(palette);
        FUN_00416710(0);
        return 1;
    }
    if (DAT_004d5d70 == 10) {
        FUN_00415900(DAT_004ea3d0);
        memset(palette, 0, sizeof(palette));
        FUN_004168d0(palette);
        screen = FUN_00416850();
        memset(screen, 0, DAT_0044e128 * DAT_0044e12c);
        FUN_004168b0();
        FUN_00416710(0);
        return 0;
    }
    return 0;
}
