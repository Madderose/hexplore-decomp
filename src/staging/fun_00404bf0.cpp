#include "hexplore_types.h"

typedef struct Fun00404bf0Point {
    u8 x;
    u8 y;
} Fun00404bf0Point;

typedef struct Fun00404bf0Info {
    u8 reserved_00[0x18];
    s32 field_18;
    u8 reserved_1c[0x08];
    s32 field_24;
    u8 reserved_28[0x60];
    s32 field_88;
    s32 field_8c;
} Fun00404bf0Info;

typedef struct Fun00404bf0Path {
    s32 active;
    s32 point_count;
    s32 point_index;
    s32 start_time;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 target_x;
    s32 target_y;
    u8 reserved_24[0x04];
    s32 field_28;
    s32 field_2c;
    s32 tick;
    u8 reserved_34[0x10];
    Fun00404bf0Point points[0x22];
} Fun00404bf0Path;

typedef struct Fun00404bf0Mover {
    u32 flags;
    u8 reserved_004[0x08];
    u32 field_0c;
    u8 reserved_010[0x64];
    Fun00404bf0Info *info;
    u8 reserved_078[0x08];
    s32 field_80;
    u8 reserved_084[0x04];
    s32 field_88;
    s32 field_8c;
    u8 reserved_090[0x04];
    s32 field_94;
    s32 field_98;
    s32 field_9c;
    s32 field_a0;
    s32 field_a4;
    u8 reserved_0a8[0x0c];
    Fun00404bf0Path path;
    s32 x;
    s32 y;
} Fun00404bf0Mover;

HEXPLORE_STATIC_ASSERT(sizeof(Fun00404bf0Mover) == 0x144, fun_00404bf0_mover_size);

extern "C" u8 FUN_00423990(Fun00404bf0Info *info, s32 x, s32 y);
extern "C" s32 FUN_0040f610(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 from_x, s32 from_y,
                             s32 to_x, s32 to_y, u8 mask, Fun00404bf0Point *points, s32 max_points);
extern "C" s32 FUN_00416d70(void);

// @hexplore 0x00404bf0
// src: EXE 0x00404bf0
extern "C" s32 FUN_00404bf0(Fun00404bf0Info *info, Fun00404bf0Mover *mover, s32 x, s32 y)
{
    u32 tile_flags;
    Fun00404bf0Path *path;

    if (info == mover->info) {
        path = &mover->path;
        tile_flags = FUN_00423990(mover->info, x >> 4, y >> 4);
        if (tile_flags & 0xb) {
            return 0;
        }
        path->point_count = FUN_0040f610(info->field_24, info->field_88, info->field_8c,
                                         info->field_18, mover->x, mover->y,
                                         x >> 4, y >> 4, (u8)(mover->field_0c & ~4),
                                         path->points, 0x20);
        path->field_10 = mover->field_88;
        path->field_14 = mover->field_8c;
        mover->field_98 = 0;
        mover->field_9c = 0;
        mover->field_a0 = 0;
        mover->field_a4 = 0;
        path->target_x = x;
        path->target_y = y;
        path->tick = 0;
        path->point_index = 0;

        if (path->point_count != 0) {
            path->active = 1;
            if (!(mover->flags & 4)) {
                mover->flags |= 0xc;
                path->field_18 = mover->field_94;
                path->field_28 = mover->x;
                path->field_2c = mover->y;
                path->start_time = FUN_00416d70();
                mover->field_98 = 0;
                mover->field_80 = 0;
            }
            return 1;
        }
        mover->path.points[mover->path.point_index].x = (u8)mover->x;
        mover->path.points[mover->path.point_index].y = (u8)mover->y;
        mover->path.points[mover->path.point_index + 1].x = (u8)mover->x;
        mover->path.points[mover->path.point_index + 1].y = (u8)mover->y;
        return 0;
    }
    return 0;
}
