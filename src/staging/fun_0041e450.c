#include "hexplore_types.h"

typedef struct Fun0041e450Context {
    u8 reserved_00[0x0c];
    char dir[1];
} Fun0041e450Context;

extern s32 DAT_00453c00;
extern s32 DAT_00453bfc;
extern s32 DAT_00453bf8;
extern char DAT_00453c08[];

extern void FUN_0042b370(char *dst, const char *format, ...);
extern void *FUN_00416850(void);
extern void *FUN_004205d0(void);
extern void FUN_00401230(const char *path, void *src, void *palette, s32 width, s32 height);
extern void FUN_004168b0(void);

// @hexplore 0x0041e450
// src: EXE 0x0041e450
void FUN_0041e450(Fun0041e450Context *ctx)
{
    char path[256];
    void *surface;

    if (DAT_00453c00 != 0) {
        FUN_0042b370(path, DAT_00453c08, ctx->dir, DAT_00453bf8, DAT_00453bfc);
        surface = FUN_00416850();
        FUN_00401230(path, surface, FUN_004205d0(), 640, 480);
        FUN_004168b0();
        DAT_00453bfc++;
    }
}
