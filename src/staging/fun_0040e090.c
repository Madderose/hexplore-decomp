#include <string.h>
#include <math.h>
/* Nothing from stdlib.h is called; MSVC 4.1 needs its symbol-table context to
 * order the operands of the range/distance compares below. */
#include <stdlib.h>

#include "hexplore_types.h"

typedef struct Fun0040e090TypeInfo {
    u32 flags;
    u32 reserved_04;
    s32 range;
    u8 reserved_0c[0x40];
    s32 reveal_radius;
    u8 reserved_50[0x10];
} Fun0040e090TypeInfo;

extern Fun0040e090TypeInfo DAT_004401a8[];
extern const f64 DAT_0043e070;
extern const f64 DAT_0043e068;
extern const f64 DAT_0043e078;

extern s32 FUN_00405430(void *world, s32 mode, s32 from_x, s32 from_y, s32 to_x, s32 to_y,
                        s32 min_x, s32 min_y, s32 max_x, s32 max_y, s32 *out_x, s32 *out_y);
extern void FUN_0040dd10(void *world, s32 type_index, s32 value, u32 flags, s32 from_x, s32 from_y,
                         s32 to_x, s32 to_y, s32 direction, s32 *follow_x, s32 *follow_y,
                         s32 *height_x, s32 *height_y, s32 primary);
extern s32 FUN_00415e40(f64 value);
extern void FUN_00423c70(void *world);
extern void FUN_00425660(void *world, s32 center_x, s32 center_y, s32 radius);

#define FUN0040E090_LAUNCH(shot_angle)                                                        \
    hit_x = FUN_00415e40(cos(radians) * reach) + start_x;                                     \
    hit_y = FUN_00415e40(sin(radians) * reach) + start_y;                                     \
    FUN_0040dd10(world, type_index, value, flags, start_x, start_y, hit_x, hit_y,             \
                 (shot_angle), follow_x, follow_y, height_x, height_y, 0);

#define FUN0040E090_FIRST(shot_angle, scaled_reach)                                           \
    {                                                                                         \
        f64 radians = (shot_angle) * DAT_0043e068 * DAT_0043e070;                             \
        reach = (scaled_reach);                                                               \
        FUN0040E090_LAUNCH(shot_angle)                                                        \
    }

#define FUN0040E090_FIRE(shot_angle)                                                          \
    {                                                                                         \
        f64 radians = (shot_angle) * DAT_0043e068 * DAT_0043e070;                             \
        FUN0040E090_LAUNCH(shot_angle)                                                        \
    }

// @hexplore 0x0040e090
// src: EXE 0x0040e090
void FUN_0040e090(void *world, s32 type_index, s32 value, u32 flags, s32 from_x, s32 from_y,
                  s32 to_x, s32 to_y, s32 direction, s32 *follow_x, s32 *follow_y, s32 *height_x,
                  s32 *height_y)
{
    Fun0040e090TypeInfo *info;
    s32 start_x;
    s32 start_y;
    s32 distance_y;
    s32 distance;
    s32 end_x;
    s32 end_y;
    s32 hit_x;
    s32 hit_y;
    s32 length;
    s32 angle;
    s32 index;
    f64 radians;
    f64 reach;

    info = &DAT_004401a8[type_index];
    distance = to_x - from_x;
    if (distance < 0) {
        distance = -distance;
    }
    distance_y = to_y - from_y;
    if (distance_y < 0) {
        distance_y = -distance_y;
    }
    distance = distance > distance_y ? distance : distance_y;
    start_x = (from_x << 4) + 8;
    start_y = (from_y << 4) + 8;
    end_x = (to_x << 4) + 8;
    end_y = (to_y << 4) + 8;
    if ((info->flags & 1) && !(info->flags & 0x18)) {
        FUN_00405430(world, 0xb, from_x, from_y, to_x, to_y, from_x - info->range,
                     from_y - info->range, from_x + info->range, from_y + info->range, &hit_x,
                     &hit_y);
        start_x = (hit_x << 4) + 8;
        start_y = (hit_y << 4) + 8;
        end_x = start_x;
        end_y = start_y;
    }
    if (flags & 0x8000000) {
        FUN_00405430(world, 0xb, from_x, from_y, to_x, to_y, from_x - info->range,
                     from_y - info->range, from_x + info->range, from_y + info->range, &hit_x,
                     &hit_y);
        end_x = (hit_x << 4) + 8;
        end_y = (hit_y << 4) + 8;
    } else if ((info->flags & 2) && distance <= 1) {
        if (distance == 0) {
            distance = 0x1e0;
            if (info->flags & 0x40) {
                distance = info->range << 4;
            }
            radians = direction * DAT_0043e068 * DAT_0043e070;
            reach = distance;
            end_x = FUN_00415e40(cos(radians) * reach) + start_x;
            end_y = FUN_00415e40(sin(radians) * reach) + start_y;
            distance >>= 4;
        } else if (!(info->flags & 0x40)) {
            radians = direction * DAT_0043e068 * DAT_0043e070;
            end_x = FUN_00415e40(cos(radians) * DAT_0043e078) + start_x;
            end_y = FUN_00415e40(sin(radians) * DAT_0043e078) + start_y;
            distance = 0x1e;
        }
    }

    if ((info->flags & 0x100) && (info->flags & 0x200)) {
        if (info->flags & 2) {
            if (info->flags & 0x40) {
                length = info->range > distance ? distance << 4 : info->range << 4;
                distance = length;
            } else {
                distance = 0x1e0;
            }
            angle = (direction - 0x80) & 0x7ff;
            FUN0040E090_FIRST(angle, distance)
            angle = (direction - 0x100) & 0x7ff;
            FUN0040E090_FIRE(angle)
            angle = (direction + 0x100) & 0x7ff;
            FUN0040E090_FIRE(angle)
            angle = (direction + 0x80) & 0x7ff;
            FUN0040E090_FIRE(angle)
        }
    } else if (info->flags & 0x100) {
        if (info->flags & 2) {
            angle = (direction + 0x80) & 0x7ff;
            if (info->flags & 0x40) {
                length = info->range > distance ? distance << 4 : info->range << 4;
            } else {
                length = 0x1e0;
            }
            FUN0040E090_FIRST(angle, length)
            angle = (direction - 0x80) & 0x7ff;
            FUN0040E090_FIRE(angle)
        }
    } else if (info->flags & 0x200) {
        if (info->flags & 2) {
            angle = direction;
            if (info->flags & 0x40) {
                length = info->range > distance ? distance << 4 : info->range << 4;
            } else {
                length = 0x1e0;
            }
            reach = length;
            for (index = 0; index < 3; index++) {
                angle = (angle + 0x200) & 0x7ff;
                FUN0040E090_FIRE(angle)
            }
        }
    } else if (info->flags & 0x400) {
        if (info->flags & 2) {
            if (info->flags & 0x40) {
                length = info->range > distance ? distance << 4 : info->range << 4;
            } else {
                length = 0x1e0;
            }
            angle = direction;
            reach = length;
            for (index = 0; index < 7; index++) {
                angle = (angle + 0x100) & 0x7ff;
                FUN0040E090_FIRE(angle)
            }
        }
    }

    if (info->flags & 0x8000) {
        FUN_00425660(world, to_x, to_y, info->reveal_radius);
    }
    if (info->flags & 0x10000) {
        FUN_00423c70(world);
    }
    if ((info->flags & 0x10) && (info->flags & 0x8000)) {
        end_x = start_x;
        end_y = start_y;
    }
    FUN_0040dd10(world, type_index, value, flags, start_x, start_y, end_x, end_y, direction,
                 follow_x, follow_y, height_x, height_y, 1);
}
