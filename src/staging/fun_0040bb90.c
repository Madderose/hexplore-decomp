#include <math.h>

#include "hexplore_types.h"

typedef struct Fun0040bb90View {
    u8 reserved_00[0x2c];
    s32 active;
    u8 reserved_30[0x58];
    s32 width;
    s32 height;
    u8 reserved_90[0x30];
    s32 angle;
} Fun0040bb90View;

typedef struct Fun0040bb90Point {
    s32 x;
    s32 y;
} Fun0040bb90Point;

// @sym __ftol 0x0042af6c
extern s32 DAT_00440150;
extern s32 DAT_00440154;
extern s32 DAT_00440158;
extern s32 DAT_0044015c;
extern s32 DAT_00440160;
extern s32 DAT_0044019c;
extern s32 DAT_0044e130;
extern s32 DAT_0044e134;
extern s32 DAT_0044e138;
extern s32 DAT_0044e13c;
extern s32 DAT_004e5f74;

extern u32 FUN_00416b50(void);
extern void FUN_0040b810(Fun0040bb90View *view, s32 mode);
extern void FUN_00420e90(u8 *surface, s32 left, s32 top, s32 width, s32 height,
    s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9);
extern void FUN_00409160(u8 *surface, s32 x0, s32 y0, s32 x1, s32 y1, u8 color);

static __inline void rotate_corner(Fun0040bb90Point *point, f64 side, f64 depth, f64 cosine,
    f64 sine, f64 x, f64 y)
{
    f64 turned_x = side * cosine - depth * sine;
    f64 turned_y = side * sine + depth * cosine;

    point->x = (s32)(turned_x + x);
    point->y = (s32)(turned_y + y);
}

// @hexplore 0x0040bb90
// src: EXE 0x0040bb90
void FUN_0040bb90(u8 *surface, Fun0040bb90View *view, f64 x, f64 y)
{
    s32 now;
    f64 radians;
    f64 reach;
    f64 far_depth;
    f64 near_depth;
    f64 sine;
    f64 cosine;
    Fun0040bb90Point corners[4];
    s32 i;
    s32 next;
    s32 middle_x;
    s32 middle_y;
    s32 start_x;
    s32 start_y;

    if (!view->active) {
        return;
    }
    now = FUN_00416b50();
    if (DAT_0044019c > now) {
        DAT_0044019c = 0;
    }
    if (DAT_0044019c + 2000 < now) {
        FUN_0040b810(view, 0);
        DAT_0044019c = now;
    }
    FUN_00420e90(surface, 1, 1, 150, 90, DAT_00440150, DAT_0044015c, DAT_00440160,
        DAT_00440154, DAT_00440158);
    if (DAT_004e5f74) {
        return;
    }
    radians = view->angle * 3.141592653589793;
    radians *= 1.0 / 1024.0;
    cosine = cos(radians);
    sine = sin(radians);
    reach = DAT_0044015c * 320 / view->width;
    far_depth = DAT_00440160 * 400 / view->height;
    near_depth = DAT_00440160 * 100 / view->height;
    x *= DAT_0044015c;
    x /= view->width;
    y *= DAT_00440160;
    y /= view->height;
    rotate_corner(&corners[0], 0.0, near_depth, cosine, sine, x, y);
    rotate_corner(&corners[1], 0.0, far_depth, cosine, sine, x, y);
    rotate_corner(&corners[2], reach, far_depth, cosine, sine, x, y);
    rotate_corner(&corners[3], reach, near_depth, cosine, sine, x, y);
    DAT_0044e13c = 1;
    DAT_0044e130 = 1;
    DAT_0044e138 = 150;
    DAT_0044e134 = 90;
    for (i = 0; i < 4; i++) {
        corners[i].x = DAT_0044015c - (corners[i].x >> 4) + DAT_00440154;
        corners[i].y = (corners[i].y >> 4) + DAT_00440158 + 1;
    }
    next = 1;
    for (i = 0; i < 4; i++) {
        FUN_00409160(surface, corners[i].x, corners[i].y, corners[next].x,
            corners[next].y, 0xff);
        next = (next + 1) & 3;
    }
    middle_x = ((corners[2].x - corners[1].x) >> 1) + corners[1].x;
    middle_y = ((corners[2].y - corners[1].y) >> 1) + corners[1].y;
    start_x = ((corners[3].x - corners[0].x) >> 1) + corners[0].x;
    start_y = ((corners[3].y - corners[0].y) >> 1) + corners[0].y;
    FUN_00409160(surface, start_x, start_y, middle_x, middle_y, 0xff);
    start_x = ((corners[1].x - corners[0].x) >> 1) + corners[0].x;
    start_y = ((corners[1].y - corners[0].y) >> 1) + corners[0].y;
    FUN_00409160(surface, start_x, start_y, middle_x, middle_y, 0xff);
    start_x = ((corners[3].x - corners[2].x) >> 1) + corners[2].x;
    start_y = ((corners[3].y - corners[2].y) >> 1) + corners[2].y;
    FUN_00409160(surface, start_x, start_y, middle_x, middle_y, 0xff);
    DAT_0044e130 = 0;
    DAT_0044e13c = 0;
    DAT_0044e134 = 479;
    DAT_0044e138 = 639;
}
