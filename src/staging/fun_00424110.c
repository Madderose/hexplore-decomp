#include "hexplore_types.h"
#include <math.h>

typedef struct Fun00424110Bounds {
    s32 unknown_00;
    s32 width;
    s32 height;
} Fun00424110Bounds;

static __inline void rotate_deltas(f64 cosine, f64 sine, s32 delta_x, s32 delta_y,
                                   s32 *turned_x, s32 *turned_y)
{
    *turned_x = (s32)(cosine * delta_x - sine * delta_y);
    *turned_y = (s32)(sine * delta_x + cosine * delta_y);
}

// @sym __ftol 0x0042af6c
// @hexplore 0x00424110
// src: EXE 0x00424110
void FUN_00424110(Fun00424110Bounds *bounds, f64 *x, f64 *y, s32 angle)
{
    f64 start_x = *x;
    f64 start_y = *y;
    f64 limit;
    f64 radians;
    f64 sine;
    f64 cosine;
    s32 delta_x;
    s32 delta_y;
    s32 turned_x;
    s32 turned_y;

    if (*x < 96.0) {
        *x = 96.0;
    }
    if (*y < 96.0) {
        *y = 96.0;
    }
    limit = (bounds->width - 6) * 16;
    if (*x > limit) {
        *x = limit;
    }
    limit = (bounds->height - 6) * 16;
    if (*y > limit) {
        *y = limit;
    }
    delta_x = -(s32)(start_x - *x);
    delta_y = (s32)(start_y - *y);
    radians = angle * 3.141592653589793;
    radians /= 1024.0;
    sine = sin(radians);
    cosine = cos(radians);
    rotate_deltas(cosine, sine, delta_x, delta_y, &turned_x, &turned_y);
    *x = cosine * turned_x + sine * turned_y + start_x;
    *y = sine * turned_x - cosine * turned_y + start_y;
}
