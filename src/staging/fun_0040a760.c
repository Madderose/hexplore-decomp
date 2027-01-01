#include "hexplore_types.h"

typedef struct Fun0040a760Actor {
    u8 pad_00[0x1dc];
    s32 owner_id;
    u8 pad_1e0[0xd0];
    s32 tile_x;
    s32 tile_y;
} Fun0040a760Actor;

typedef struct Fun0040a760Entry {
    s32 x;
    s32 y;
    u8 pad_08[0x3c8];
} Fun0040a760Entry;

extern u32 DAT_004e6098;
extern s32 DAT_004e5fe4;
extern Fun0040a760Entry DAT_0044e6b0[];
extern s32 DAT_00453bb0;
extern s32 DAT_004e5f58;

extern s32 FUN_00422ac0(s32 handle);
extern s32 FUN_00419900(s32 owner_id, s32 kind, s32 arg2);
extern void FUN_00422970(s32 handle);
extern s32 FUN_0040a600(s32 dst_x, s32 dst_y, s32 src_x, s32 src_y);
extern s32 FUN_00421da0(s32 arg0, s32 arg1, s32 arg2);
extern s32 FUN_0041d970(s32 arg);

// @hexplore 0x0040a760
// src: EXE 0x0040a760
void FUN_0040a760(Fun0040a760Actor *actor, s32 arg1, s32 arg2, s32 *out_handle,
                  s32 target_x, s32 target_y, s32 mode)
{
    s32 y;
    s32 x;
    s32 dy;
    s32 dx;
    s32 local_handle;
    s32 idx;
    s32 result;

    if (DAT_004e6098 & 4) {
        *out_handle = -1;
        return;
    }

    x = actor->tile_x;
    dx = x - target_x;
    if (dx < 0) {
        dx = -dx;
    }
    y = actor->tile_y;
    dy = y - target_y;
    if (dy < 0) {
        dy = -dy;
    }
    if (dy >= dx) {
        dx = dy;
    }
    if (dx <= 1) {
        return;
    }

    if (out_handle == 0) {
        local_handle = -1;
        out_handle = &local_handle;
    }

    if (mode == 2) {
        *out_handle = FUN_00422ac0(*out_handle);
        if (*out_handle != -1) {
            return;
        }
    }

    idx = FUN_00419900(actor->owner_id, 8, DAT_004e5fe4);
    if (idx == -1 && *out_handle != -1) {
        FUN_00422970(*out_handle);
        *out_handle = -1;
        return;
    }

    result = FUN_0040a600(DAT_0044e6b0[idx].x, DAT_0044e6b0[idx].y, x, y);
    if (result == -1) {
        return;
    }

    if (*out_handle != -1 && mode == 0) {
        FUN_00422970(*out_handle);
    }

    switch (DAT_00453bb0) {
    case 1:
        *out_handle = FUN_00421da0(arg1, arg2, result);
        break;
    case 2:
        {
            s32 tmp = FUN_0041d970(3);
            *out_handle = FUN_00421da0(DAT_004e5f58, tmp, result);
        }
        break;
    }
}
