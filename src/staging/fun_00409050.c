#include <stdlib.h>

#include "hexplore_types.h"

struct Fun00409050Point {
    s32 position;
    s32 speed;
};

extern s32 DAT_005772a0[200];
extern struct Fun00409050Point DAT_00575cc0[700];
extern s32 FUN_0042b830(void);

static __inline s32 magnitude_00409050(s32 value)
{
    if (value < 0) {
        value = -value;
    }
    return value;
}

// @hexplore 0x00409050
// src: EXE 0x00409050
void FUN_00409050(void)
{
    s32 fine = 0;
    s32 coarse = 0;
    s32 step;
    s32 i;
    s32 *cell = DAT_005772a0;
    struct Fun00409050Point *point;

    for (i = 200; i != 0; i--) {
        step = FUN_0042b830() % 10 - 5;
        step += coarse;
        if (magnitude_00409050(step) <= 1) {
            coarse = step;
            *cell = step << 10;
        }
        step = FUN_0042b830() % 10 - 5;
        step += fine;
        if (magnitude_00409050(step) <= 1) {
            fine = step;
            *cell += step * 2;
        }
        cell++;
    }

    point = DAT_00575cc0;
    for (i = 700; i != 0; i--) {
        point->position = (FUN_0042b830() % 512) << 10;
        point->position += (FUN_0042b830() % 512) * 2;
        point->speed = FUN_0042b830() % 99 + 2;
        point++;
    }
}
