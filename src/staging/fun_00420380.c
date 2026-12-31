#include <stdlib.h>
#include <string.h>

#include "hexplore_types.h"

struct Fun00420380Color {
    u32 red;
    u32 green;
    u32 blue;
};

extern struct Fun00420380Color DAT_004ed0a0[256];
extern struct Fun00420380Color DAT_004f00a0[256];
extern u8 DAT_004c5d70[256 * 256];
extern u8 DAT_004ebaa0[64 * 64];
extern u8 DAT_00485d70[64 * 64 * 64];
extern void FUN_00420330(u32 step);

// @hexplore 0x00420380
// src: EXE 0x00420380
void FUN_00420380(u32 step)
{
    struct Fun00420380Color* shade;
    u8* dst;
    s32 i;
    s32 j;

    FUN_00420330(step);
    shade = DAT_004ed0a0;
    dst = DAT_004c5d70;
    for (i = 0; i < 256; i++) {
        struct Fun00420380Color* entry = DAT_004f00a0;
        struct Fun00420380Color color;

        color.red = shade->red;
        color.green = shade->green;
        color.blue = shade->blue;
        for (j = 0; j < 256; j++) {
            *dst = DAT_00485d70[(((DAT_004ebaa0[entry->red | color.red] << 6)
                | DAT_004ebaa0[entry->green | color.green]) << 6)
                | DAT_004ebaa0[entry->blue | color.blue]];
            entry++;
            dst++;
        }
        shade++;
    }
}
