#include "hexplore_types.h"

struct Fun00410ff0Context {
    u8 pad_00[0x14];
    s32 field_14;
};

struct Fun00410ff0Entry {
    u8 pad_00[0x10];
    s32 handle;
};

extern s32 DAT_004e5f58;
extern struct Fun00410ff0Entry* FUN_00410f70(struct Fun00410ff0Context* ctx,
                                             s32 flag, s32 x, s32 y, s32 param);
extern void FUN_0040a680(struct Fun00410ff0Context* ctx, s32 global_val,
                         s32 arg4, s32* handle_ptr, s32 cell_x, s32 cell_y,
                         s32 zero);

// @hexplore 0x00410ff0
// src: EXE 0x00410ff0
struct Fun00410ff0Entry* FUN_00410ff0(struct Fun00410ff0Context* ctx, s32 flag,
                                      s32 x, s32 y, s32 arg4)
{
    struct Fun00410ff0Entry* entry;

    entry = FUN_00410f70(ctx, flag, x, y, ctx->field_14);
    if (entry != 0 && arg4 != -1) {
        FUN_0040a680(ctx, DAT_004e5f58, arg4, &entry->handle, x >> 4, y >> 4, 0);
    }
    return entry;
}
