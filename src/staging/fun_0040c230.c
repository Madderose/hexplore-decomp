#include <math.h>
#include "hexplore_types.h"

typedef struct Fun0040c230View {
    u8 unknown_000[0x88];
    s32 map_width;
    s32 map_height;
    u8 unknown_090[0x30];
    s32 angle;
} Fun0040c230View;

extern s32 DAT_00440188;
extern s32 DAT_0044018c;
extern s32 DAT_00440190;
extern s32 DAT_00440194;
extern s32 DAT_00440198;

static __inline void rotate_point(f64 radians, f64 delta_x, f64 delta_y, s32 center_x,
                                  s32 center_y, s32 *screen_x, s32 *screen_y)
{
    *screen_x = ((s32)(delta_x * cos(radians) - delta_y * sin(radians)) >> 2) + center_x;
    *screen_y = ((s32)(delta_x * sin(radians) + delta_y * cos(radians)) >> 3) + center_y;
}

// @sym __ftol 0x0042af6c
// @hexplore 0x0040c230
// src: EXE 0x0040c230
void FUN_0040c230(const Fun0040c230View *view, s32 world_x, s32 world_y, s32 reverse)
{
    s32 angle;
    f64 radians;

    DAT_00440198 = reverse;
    angle = view->angle;
    if (reverse == 0) {
        world_x -= view->map_width * 8;
        world_y = view->map_height * 16 - world_y;
        world_y -= view->map_height * 8;
        DAT_00440188 = 320;
        DAT_0044018c = 240;
        radians = angle * 3.141592653589793;
        radians /= 1024.0;
        rotate_point(radians, world_x, world_y, 320, 240, &DAT_00440190, &DAT_00440194);
    } else {
        world_x -= view->map_width * 8;
        world_y = view->map_height * 16 - world_y;
        world_y -= view->map_height * 8;
        DAT_00440190 = 320;
        DAT_00440194 = 150;
        radians = angle * 3.141592653589793;
        radians /= 1024.0;
        rotate_point(radians, world_x, world_y, 320, 150, &DAT_00440188, &DAT_0044018c);
    }
}
