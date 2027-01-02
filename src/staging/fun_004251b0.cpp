// <locale.h> declares nothing used here: MSVC 4.1 breaks register and operand
// order ties by symbol-table order, and this context reproduces the original.
#include <locale.h>
#include "hexplore_types.h"

typedef struct Fun004251b0Context {
    u8 pad00[0x08];
    s32 episode;
    s32 level;
    s32 map;
    u8 pad14[0x2c - 0x14];
    u8 *ptr2c;
    u8 pad30[0x40 - 0x30];
    s32 *table40;
    s32 count44;
    u8 pad48[0x58 - 0x48];
    u8 *ptr58;
    u8 pad5c[0x74 - 0x5c];
    u8 *ptr74;
    u8 *ptr78;
    u8 pad7c[0x88 - 0x7c];
    s32 height;
    s32 width;
    u8 pad90[0xdc - 0x90];
    s32 *table_dc;
    s32 count_e0;
    u8 *ptr_e4;
    s32 count_e8;
    u8 pad_ec[0xf4 - 0xec];
    u8 *ptr_f4;
    u8 pad_f8[0x100 - 0xf8];
    u8 *file_buf;
} Fun004251b0Context;

extern "C" {
extern char DAT_004d70bc[];
extern char DAT_0044cd9c[];
extern char DAT_0044cda4[];
extern s32 FUN_0042b370(char *dst, const char *fmt, ...);
extern void FUN_00417090(char *path);
extern s32 FUN_00406e40(const char *path, s32 mode);
extern s32 FUN_00406f60(s32 handle);
extern u8 *FUN_004157d0(s32 size, s32 tag);
extern void FUN_00406fc0(s32 handle, void *buf, s32 size);
extern void FUN_00407000(s32 handle);
extern void FUN_00411470(Fun004251b0Context *ctx, u8 *entry);
}

// @hexplore 0x004251b0
// src: EXE 0x004251b0
extern "C" void FUN_004251b0(s32 unused, Fun004251b0Context *ctx)
{
    char path[256];
    u8 *cursor;
    s32 j;
    u8 *base;
    s32 offset;
    s32 stride;
    u8 *section;
    s32 i;
    s32 size;
    s32 k;
    s32 file;

    (void)unused;
    FUN_0042b370(path, DAT_004d70bc, DAT_0044cd9c, ctx->episode, DAT_0044cda4, ctx->level,
                 ctx->episode, ctx->level, ctx->map);
    FUN_00417090(path);
    file = FUN_00406e40(path, 1);
    size = FUN_00406f60(file);
    ctx->file_buf = FUN_004157d0(size, 0x8007);
    FUN_00406fc0(file, ctx->file_buf, size);
    FUN_00407000(file);
    base = ctx->file_buf;
    offset = *(s32 *)ctx->file_buf;
    ctx->table40 = (s32 *)(base + 4);
    for (i = 0; i < ctx->count44; i++) {
        ctx->table40[i] = ctx->table40[i] + (s32)base;
    }
    cursor = base + offset;
    offset = *(s32 *)cursor;
    ctx->ptr58 = cursor + 4;
    cursor = base + offset;
    stride = (ctx->width * ctx->height + 3) & ~3;
    if (ctx->width > 90) {
        stride = (((ctx->height * 90) / ctx->width) * 90 + 3) & ~3;
    }
    ctx->ptr2c = cursor;
    cursor += stride;
    section = base + *(s32 *)cursor;
    cursor += 4;
    ctx->ptr74 = cursor;
    ctx->ptr78 = cursor + *(s32 *)(cursor + 8) + 0x10;
    offset = *(s32 *)section;
    ctx->table_dc = (s32 *)(section + 4);
    for (k = 0; k < ctx->count_e0; k++) {
        ctx->table_dc[k] = ctx->table_dc[k] + (s32)base;
    }
    cursor = base + offset;
    ctx->ptr_e4 = cursor;
    cursor += 0xaf0;
    for (j = 0; j < ctx->count_e8; j++) {
        FUN_00411470(ctx, ctx->ptr_e4 + j * 0x1c);
    }
    ctx->ptr_f4 = cursor;
}
