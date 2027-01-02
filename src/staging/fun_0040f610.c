/*
 * Keep the include list, the extern order and the local declaration order.
 * MSVC 4 chooses compare operand order and registers from symbol table
 * positions, so changing any of them can break the byte match. <direct.h> is
 * not used by this function and is included only to supply that context.
 */
#include <windows.h>
#include <direct.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hexplore_types.h"

typedef struct Fun0040f610Point {
    u8 x;
    u8 y;
} Fun0040f610Point;

extern s32 DAT_00449110;
extern s32 DAT_00449114;
extern s32 DAT_004e7498;
extern u16 DAT_004e749c;
extern u16 *DAT_004e74a0[];
extern u8 DAT_004e7630;
extern u8 DAT_004e7634;
extern u32 DAT_004e7638[];
extern u16 DAT_004e8638[];
extern u16 DAT_004e8e38;
extern u16 DAT_004e963c;
extern u16 DAT_004e9640[];
extern u16 DAT_004e9708;
extern s32 *DAT_004e970c;
extern s32 DAT_004e9718;
extern Fun0040f610Point *DAT_004e9710;
extern u8 *DAT_004e9714;
extern s32 DAT_004e971c;
extern s32 FUN_0040eed0(u8 mask, Fun0040f610Point *points, s32 *count);
extern s32 FUN_0040efc0(s32 first_x, s32 first_y, s32 second_x, s32 second_y, u8 mask);
extern void FUN_0040f2a0(u8 x1, u8 y1, u8 x2, u8 y2, u8 point_x, u8 point_y, u8 *out_x, u8 *out_y);
extern s32 FUN_0040f3c0(u8 start_x, u8 start_y, u8 goal_x, u8 goal_y, u8 mask);
extern s32 FUN_004102e0(u8 from_x, u8 from_y, u8 to_x, u8 to_y, u8 start_x, u8 start_y,
                        u8 *hit_x, u8 *hit_y, u8 mask);
extern s32 FUN_004104d0(u8 start_x, u8 start_y, u8 end_x, u8 end_y, u8 from_x, u8 from_y,
                        u8 *out_x, u8 *out_y, u8 mask);
extern s32 FUN_00410670(u8 start_x, u8 start_y, u8 goal_x, u8 goal_y, u8 next_x, u8 next_y,
                        u8 mask, Fun0040f610Point *path);
extern u16 FUN_00410da0(u8 from_x, u8 from_y, u8 to_x, u8 to_y);
extern s32 FUN_00416b10(void);
extern void FUN_0042b860(void *destination, void *source, u32 size);

#define CELL(x, y) ((DAT_004e9714 + (y) * DAT_004e971c)[x])

// @hexplore 0x0040f610
// src: EXE 0x0040f610
s32 pathfind_compute_route(u8 *cells, s32 width, s32 height, u16 *graph, u8 from_x, u8 from_y,
                 u8 to_x, u8 to_y, u8 mask, Fun0040f610Point *points, s32 max_points)
{
    s32 k;
    s32 start_time;
    u8 *start_cell;
    u8 saved_start;
    u8 saved_goal;
    u8 saved_corner;
    s32 result;
    u32 *entry;
    s32 count;
    u32 best;
    s32 node;
    u16 edge;
    u16 *edges;
    s32 j;
    s32 next_node;
    u32 distance;
    u8 next_x;
    u16 trace;
    Fun0040f610Point *point;
    s32 tail;
    Fun0040f610Point near_point;
    s32 i;
    Fun0040f610Point far_point;
    Fun0040f610Point mid;
    s32 added;
    u8 cur_x;
    u8 cur_y;
    s32 ok;
    u8 next_y;
    Fun0040f610Point corner;
    Fun0040f610Point hit;
    s32 inserted;
    s32 extra;
    Fun0040f610Point detour[10];
    Fun0040f610Point path[102];

    start_time = FUN_00416b10();
    if (to_x == from_x && to_y == from_y) {
        return 0;
    }
    DAT_004e9714 = cells;
    DAT_004e971c = width;
    DAT_004e7498 = height;
    if (cells[to_y * width + to_x] & 0x10) {
        mask &= 0xef;
    }
    if (cells[to_y * width + to_x] & 0x19) {
        FUN_004104d0(from_x, from_y, to_x, to_y, to_x, to_y, &cur_x, &cur_y, (u8)(mask | 0x10));
        to_x = cur_x;
        to_y = cur_y;
        if (to_x == from_x && to_y == from_y) {
            return 0;
        }
    }
    start_cell = &cells[from_y * width + from_x];
    saved_start = *start_cell;
    *start_cell = 0;

    result = 0;
    saved_corner = 0;
    saved_goal = 0;
    DAT_004e749c = *graph++;
    DAT_004e9708 = 0;
    DAT_004e970c = (s32 *)((Fun0040f610Point *)graph + DAT_004e749c);
    DAT_004e9710 = (Fun0040f610Point *)graph;
    DAT_004e9718 = 0;
    DAT_004e963c = 1;
    DAT_004e9710[0].x = from_x;
    DAT_004e9710[0].y = from_y;
    DAT_004e9710[1].x = to_x;
    DAT_004e9710[1].y = to_y;
    DAT_004e970c[0] = 0;
    DAT_004e8e38 = 0;

    if (FUN_0040efc0(from_x, from_y, to_x, to_y, (u8)(mask & 0x5d))) {
        path[0].x = from_x;
        path[0].y = from_y;
        path[1].x = to_x;
        path[1].y = to_y;
        count = 2;
    } else {
        if (!FUN_0040f3c0(from_x, from_y, to_x, to_y, mask)) {
            goto done;
        }
        for (i = 0, entry = DAT_004e7638; i < DAT_004e749c; i++, entry++) {
            *entry = 0x7fffffff;
        }
        DAT_004e7638[DAT_004e9708] = 0;
        for (;;) {
            best = 0xffffffff;
            for (j = 0, entry = DAT_004e7638; j < DAT_004e749c; j++, entry++) {
                if (best > *entry) {
                    node = j;
                    best = *entry;
                }
            }
            if (best >= 0x7fffffff) {
                break;
            }
            if (DAT_004e963c == node) {
                break;
            }
            edges = (u16 *)((u8 *)DAT_004e970c + DAT_004e970c[node]);
            count = *edges++;
            DAT_004e7638[node] |= 0x80000000;
            for (k = 0; k < count; edges++, k++) {
                edge = *edges;
                next_node = edge & 0x3ff;
                if (next_node == 0x3ff) {
                    continue;
                }
                edge >>= 8;
                if ((u16)(edge & mask) & ~3) {
                    continue;
                }
                if (!(DAT_004e7638[next_node] & 0x80000000)) {
                    distance = FUN_00410da0(DAT_004e9710[node].x, DAT_004e9710[node].y,
                                            DAT_004e9710[next_node].x, DAT_004e9710[next_node].y)
                               + best;
                    if (DAT_004e7638[next_node] > distance) {
                        DAT_004e8638[next_node] = (u16)node;
                        DAT_004e7638[next_node] = distance;
                    }
                }
            }
        }
        if (best < 0x7fffffff) {
            count = 0;
            trace = DAT_004e963c;
            while (DAT_004e8638[trace] != DAT_004e9708) {
                trace = DAT_004e8638[trace];
                count++;
            }
            trace = DAT_004e963c;
            count += 2;
            i = count - 1;
            if (i >= 100) {
                return 0;
            }
            for (; trace != DAT_004e9708; trace = DAT_004e8638[trace]) {
                point = &DAT_004e9710[trace];
                path[i].x = point->x;
                path[i].y = point->y;
                if (trace != DAT_004e963c
                    && !FUN_0040efc0(path[i].x, path[i].y, path[i + 1].x, path[i + 1].y,
                                     (u8)(mask & 0x5d))) {
                    count = 0;
                    break;
                }
                i--;
            }
            path[0].x = from_x;
            path[0].y = from_y;
        } else {
            count = 0;
        }
    }

    if (count == 0) {
        goto done;
    }
    if (count < 2) {
        count = 2;
    }
    cur_x = path[0].x;
    cur_y = path[0].y;
    next_x = path[1].x;
    next_y = path[1].y;
    if (!FUN_0040efc0(cur_x, cur_y, next_x, next_y, mask)) {
        hit.x = DAT_004e7630;
        hit.y = DAT_004e7634;
        ok = 1;
        extra = 0;
        if ((u8)(CELL(DAT_004e7630, DAT_004e7634) & mask) & ~0xa2) {
            result = 0;
            goto done;
        }
        FUN_0040f2a0(cur_x, cur_y, next_x, next_y, hit.x, hit.y, &mid.x, &mid.y);
        if (!FUN_004102e0(cur_x, cur_y, next_x, next_y, hit.x, hit.y, &near_point.x, &near_point.y, mask)) {
            if (next_x == to_x && next_y == to_y) {
                near_point.x = to_x;
                near_point.y = to_y;
                saved_goal = CELL(to_x, to_y);
                CELL(to_x, to_y) = 0;
            } else if (FUN_004102e0(next_x, next_y, path[2].x, path[2].y, next_x, next_y,
                                    &near_point.x, &near_point.y, mask)) {
                extra = 1;
            } else {
                ok = 0;
            }
        }
        inserted = 0;
        if (ok) {
            if (count >= 99) {
                result = 0;
                goto done;
            }
            FUN_0042b860(&path[3], &path[1], count * 2 - 2);
            path[1].x = mid.x;
            path[1].y = mid.y;
            path[2].x = near_point.x;
            path[2].y = near_point.y;
            count += 2;
            inserted = 2;
        }
        if (ok) {
            added = FUN_00410670(mid.x, mid.y, near_point.x, near_point.y, hit.x, hit.y, mask, detour);
            if (added) {
                FUN_0042b860(&path[added + 2], &path[2], count * 2 - 4);
                memcpy(&path[2], detour, added * 2);
                tail = added + 1;
                count += added;
                if (extra) {
                    FUN_0042b860(&path[tail + 2], &path[tail + 2 + extra],
                                 (count - tail - extra) * 2 - 4);
                    count -= extra;
                }
                goto output;
            }
        }
        if (inserted) {
            FUN_0042b860(&path[1], &path[3], count * 2 - 6);
            count -= 2;
        }

        ok = 1;
        cur_x = path[0].x;
        cur_y = path[0].y;
        next_x = path[1].x;
        next_y = path[1].y;
        if (!FUN_004102e0(cur_x, cur_y, next_x, next_y, hit.x, hit.y, &far_point.x, &far_point.y,
                          (u8)(mask & 0xdd))) {
            extra = 0;
            if (next_x == to_x && next_y == to_y) {
                far_point.x = to_x;
                far_point.y = to_y;
            } else {
                cur_x = next_x;
                cur_y = next_y;
                next_x = path[2].x;
                next_y = path[2].y;
                if (FUN_004102e0(cur_x, cur_y, next_x, next_y, cur_x, cur_y, &far_point.x, &far_point.y,
                                 (u8)(mask & 0xdd))) {
                    extra = 1;
                } else {
                    ok = 0;
                }
            }
        }
        inserted = 0;
        if (ok) {
            FUN_0040f2a0(cur_x, cur_y, next_x, next_y, far_point.x, far_point.y, &corner.x, &corner.y);
            if (count >= 100) {
                result = 0;
                goto done;
            }
            FUN_0042b860(&path[2], &path[1], count * 2 - 2);
            count++;
            inserted = 1;
            path[1].x = mid.x;
            path[1].y = mid.y;
            if (abs(corner.x - mid.x) <= 1 && abs(corner.y - mid.y) <= 1) {
                ok = 0;
            } else {
                if (count >= 100) {
                    result = 0;
                    goto done;
                }
                FUN_0042b860(&path[3], &path[2], count * 2 - 4);
                path[2].x = corner.x;
                path[2].y = corner.y;
                count++;
                inserted = 2;
                if (!(CELL(far_point.x, far_point.y) & 0x22)) {
                    ok = 0;
                } else {
                    saved_corner = CELL(corner.x, corner.y);
                    CELL(corner.x, corner.y) = 0;
                }
            }
        }
        if (ok) {
            added = FUN_00410670(mid.x, mid.y, corner.x, corner.y, hit.x, hit.y, mask, detour);
            if (added) {
                FUN_0042b860(&path[added + 2], &path[2], count * 2 - 4);
                memcpy(&path[2], detour, added * 2);
                tail = added + 1;
                count += added;
                if (extra) {
                    FUN_0042b860(&path[tail + 2], &path[tail + 2 + extra],
                                 (count - tail - extra) * 2 - 4);
                    count -= extra;
                }
                goto output;
            }
        }
        added = count - inserted - 1;
        if (added <= 100 && added > 0) {
            FUN_0042b860(&path[1], &path[inserted + 1], added * 2);
            count -= inserted;
        } else {
            count = 0;
        }
        if (mid.x == from_x && mid.y == from_y) {
            if (!FUN_00410670(mid.x, mid.y, near_point.x, near_point.y, hit.x, hit.y, (u8)(mask & 0x7f),
                              detour)) {
                count = 0;
            }
        }
    }

output:
    for (i = 0; i < DAT_004e9718; i++) {
        *DAT_004e74a0[i] = DAT_004e9640[i];
    }
    if (count != 0) {
        FUN_0040eed0(mask, path, &count);
    }
    result = max_points < count ? max_points : count;
    if (result > 1) {
        FUN_0042b860(points, path, result * 2);
    } else {
        result = 0;
    }

done:
    DAT_00449110 += FUN_00416b10() - start_time;
    DAT_00449114++;
    if (saved_corner) {
        CELL(corner.x, corner.y) = saved_corner;
    }
    if (saved_goal) {
        CELL(to_x, to_y) = saved_goal;
    }
    *start_cell = saved_start;
    return result;
}
