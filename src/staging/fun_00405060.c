#include <float.h> /* Provides MSVC 4.1 symbol-table context for exact cmp tie-break. */
#include <stdlib.h>
#include "hexplore_types.h"

typedef struct Fun00405060Map {
    u8 unknown_00[0x24];
    u8* cells;
    u8 unknown_28[0x60];
    s32 width;
} Fun00405060Map;

/* Walks the cell line from (x0, y0) to (x1, y1); 0 if a masked cell blocks it. */
// @hexplore 0x00405060
// src: EXE 0x00405060
s32 FUN_00405060(Fun00405060Map* map, s32 x0, s32 y0, s32 x1, s32 y1, s32 mask)
{
    s32 step_x;
    s32 stride;
    u8* cell;
    s32 step_y;
    s32 delta_y;
    s32 delta_x;
    s32 error;
    s32 rise;
    s32 end_x;

    stride = map->width;
    step_x = 1;
    cell = map->cells + y0 * stride + x0;

    if (x1 == x0 && y1 == y0)
        return 1;
    if (x1 < x0)
        step_x = -1;

    step_y = 1;
    rise = y1 - y0;
    delta_x = abs(x1 - x0);
    delta_y = abs(rise);
    if (rise < 0) {
        stride = -stride;
        step_y = -1;
    }

    if (delta_y <= delta_x) {
        s32 x;
        error = delta_x / 2;
        end_x = x1 + step_x;
        for (x = x0; x != end_x; x += step_x, cell += step_x) {
            if (mask & *cell)
                return 0;
            error += delta_y;
            if (error >= delta_x) {
                if (x != x1 && (mask & *(step_x + cell)) && (mask & cell[stride]))
                    return 0;
                cell += stride;
                error -= delta_x;
            }
        }
    } else {
        s32 y, end_y;
        error = delta_y / 2;
        end_y = y1 + step_y;
        for (y = y0; y != end_y; y += step_y, cell += stride) {
            if (mask & *cell)
                return 0;
            error += delta_x;
            if (error >= delta_y) {
                if (y != y1 && (mask & *(step_x + cell)) && (mask & cell[stride]))
                    return 0;
                cell += step_x;
                error -= delta_y;
            }
        }
    }
    return 1;
}
