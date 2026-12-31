#include "hexplore_types.h"
#include <string.h>

typedef struct Fun00423cf0Ctx {
    u8 pad_00[0x78];
    u32 field_78;
    u8 pad_7c[0x04];
    u32 field_80;
    u8 pad_84[0x4c];
    u32 field_d0;
    u32 field_d4;
    u32 field_d8;
} Fun00423cf0Ctx;

extern u32 DAT_004d60b0[0x400];
extern u32 DAT_004f30d0[0x20000];
extern void FUN_00421730(u32 a, u32 b);

// @hexplore 0x00423cf0
// src: EXE 0x00423cf0
s32 FUN_00423cf0(Fun00423cf0Ctx* ctx)
{
    FUN_00421730(ctx->field_78, ctx->field_d0);
    ctx->field_d4 = ctx->field_80;
    ctx->field_d8 = ctx->field_80;
    memset(DAT_004d60b0, -1, sizeof(DAT_004d60b0));
    memset(DAT_004f30d0, 0, sizeof(DAT_004f30d0));
    return 1;
}
