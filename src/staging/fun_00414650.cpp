#include <math.h>
/*
 * <time.h> (unused) and the declaration order of the selection-box globals are
 * kept for MSVC 4.1 symbol-table context: they decide compare operand order.
 */
#include <time.h>
#include "hexplore_types.h"

// @sym __ftol 0x0042af6c
// @sym _DAT_0044e400 0x0044e400

typedef struct Fun00414650Viewer {
    u8 reserved_000[0x14];
    s32 scroll_y;
    u8 reserved_018[0x98];
    f64 camera_x;
    f64 camera_y;
    s32 heading;
} Fun00414650Viewer;

typedef struct Fun00414650Unit {
    u32 flags;
    u8 reserved_004[0x0c];
    s32 map_id;
    u8 reserved_014[0x1c8];
    Fun00414650Viewer *owner;
    u8 reserved_1e0[0x14];
    s32 x;
    s32 y;
    u8 reserved_1fc[0x1d4];
} Fun00414650Unit;

extern "C" {
extern s32 DAT_0044e150;
extern s32 DAT_0044e148;
extern s32 DAT_0044e14c;
extern s32 DAT_0044e154;
extern s32 DAT_0044e158;
extern s32 DAT_004e5f58;
extern s32 DAT_004e5f74;
extern s32 DAT_004e5fe4;
extern Fun00414650Unit DAT_0044e400[];

extern s32 FUN_00419900(s32 first, s32 second, s32 value);
extern void FUN_0040a650(s32 handle, s32 id);

// @hexplore 0x00414650
// src: EXE 0x00414650
s32 FUN_00414650(Fun00414650Viewer *viewer)
{
    if (DAT_0044e158 != 3) {
        return 0;
    }

    s32 min_x = DAT_0044e150;
    s32 min_y = DAT_0044e154;
    s32 max_x = DAT_0044e148;
    s32 max_y = DAT_0044e14c;
    if (DAT_0044e148 < DAT_0044e150) {
        min_x = DAT_0044e148;
        max_x = DAT_0044e150;
    }
    if (DAT_0044e14c < DAT_0044e154) {
        min_y = DAT_0044e14c;
        max_y = DAT_0044e154;
    }

    s32 index = FUN_00419900(0, 8, DAT_004e5fe4);
    if (index != -1 && (DAT_0044e400[index].flags & 0x400)) {
        DAT_0044e158 = 0;
        return 0;
    }

    f64 angle = viewer->heading * 3.141592653589793;
    angle *= 1.0 / 1024.0;
    f64 cos_angle = cos(angle);
    f64 sin_angle = sin(angle);
    Fun00414650Unit *unit = DAT_0044e400;
    s32 bit = 1;
    s32 result = 0;

    if (DAT_004e5f74 == 0) {
        for (s32 i = 0; i < 4; i++, unit++, bit <<= 1) {
            if ((unit->flags & 1) && unit->owner == viewer && unit->map_id == DAT_004e5fe4) {
                s32 dx = unit->x - (s32)viewer->camera_x;
                s32 dy = (s32)viewer->camera_y - unit->y;
                s32 screen_y = (s32)(dy * cos_angle + dx * sin_angle) - viewer->scroll_y + 240;
                s32 screen_x = (s32)(dx * cos_angle - dy * sin_angle) * 2 + 320;
                for (s32 step = 0; step < 3; step++) {
                    if (screen_x >= min_x && screen_x <= max_x && screen_y >= min_y && screen_y <= max_y) {
                        result |= bit;
                        break;
                    }
                    screen_y -= 25;
                }
            }
        }
    }

    DAT_0044e158 = 0;
    if (result != 0) {
        FUN_0040a650(DAT_004e5f58, 18);
    }
    return result;
}
}
