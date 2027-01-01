#include <stdlib.h>
#include <string.h>
#include "hexplore_types.h"

struct Fun0040eed0Point {
    u8 x;
    u8 y;
};

extern s32 FUN_0040efc0(s32 first_x, s32 first_y, s32 second_x, s32 second_y, void *context);
extern void FUN_0042b860(void *destination, void *source, u32 size);

// @hexplore 0x0040eed0
// src: EXE 0x0040eed0
s32 FUN_0040eed0(void *context, struct Fun0040eed0Point *points, s32 *count)
{
    s32 total = *count;
    s32 i;
    s32 next;
    s32 k;

    for (i = 0; i < total - 2; i++) {
        k = total - 1;
        for (next = i + 1; next < k; k--) {
            if (FUN_0040efc0(points[i].x, points[i].y, points[k].x, points[k].y, context)) {
                total -= k;
                FUN_0042b860(&points[i + 1], &points[k], total * 2);
                total += i + 1;
                break;
            }
        }
    }
    if (total == 2 && points[1].x == points[0].x && points[1].y == points[0].y) {
        total = 1;
    }
    if (*count != total) {
        *count = total;
        return 1;
    }
    return 0;
}
