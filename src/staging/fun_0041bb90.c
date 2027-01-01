/* Header set and declaration order affect compiler register allocation. */
#include <stdio.h>
#include "hexplore_types.h"

typedef struct Fun0041bb90Actor {
    u32 flags;
    u32 status;
    s32 field_08;
    u8 reserved_00c[0x20];
    u32 state_flags;
    u8 reserved_030[0x10c];
    s32 x;
    s32 y;
    u8 reserved_144[0x20];
} Fun0041bb90Actor;

typedef struct Fun0041bb90World {
    u8 reserved_00[0x6c];
    Fun0041bb90Actor *actors;
    s32 actor_count;
} Fun0041bb90World;

typedef struct Fun0041bb90Item {
    u8 reserved_00[0x04];
    s32 record_index;
} Fun0041bb90Item;

typedef struct Fun0041bb90Unit {
    u32 flags;
    u8 reserved_004[0x14];
    u32 field_18;
    u8 reserved_01c[0x1b0];
    s32 range;
    s32 sound_id;
    s32 sound_handle;
    u8 reserved_1d8[0x04];
    Fun0041bb90World *world;
    u8 reserved_1e0[0xd0];
    s32 x;
    s32 y;
    u8 reserved_2b8[0x0c];
    s32 last_time;
    u8 reserved_2c8[0x90];
    Fun0041bb90Item *item;
} Fun0041bb90Unit;

typedef struct Fun0041bb90Record {
    s32 type_index;
    u8 reserved_04[0x38];
} Fun0041bb90Record;

typedef struct Fun0041bb90TypeInfo {
    u32 flags;
    u8 reserved_04[0x04];
    s32 range;
    u8 reserved_0c[0x54];
} Fun0041bb90TypeInfo;

extern Fun0041bb90Record DAT_004d7104[];
extern Fun0041bb90TypeInfo DAT_004401a8[];
extern s32 DAT_00453bb4;

extern s32 FUN_00416d70(void);
extern s32 FUN_00405060(Fun0041bb90World *world, s32 from_x, s32 from_y, s32 to_x, s32 to_y, u32 flags);
extern void FUN_0040a680(Fun0041bb90World *world, s32 sound_id, s32 arg2, s32 *handle,
                         s32 x, s32 y, s32 arg6);
extern void FUN_00419a20(Fun0041bb90Unit *unit, s32 code, s32 arg1, s32 arg2);

// @hexplore 0x0041bb90
// src: EXE 0x0041bb90
void FUN_0041bb90(Fun0041bb90Unit *unit)
{
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
    s32 dx;
    s32 dy;
    s32 best_distance;
    s32 best_index;
    s32 i;
    Fun0041bb90Actor *actor;
    s32 range;
    s32 now;
    Fun0041bb90TypeInfo *info;

    if (!(unit->flags & 0x10) && unit->item != 0 && !(unit->flags & 0x1000)) {
        now = FUN_00416d70();
        if (unit->last_time + 700 <= now) {
            info = &DAT_004401a8[DAT_004d7104[unit->item->record_index].type_index];
            if (!(info->flags & 0x10)) {
                if (unit->flags & 0x2000) {
                    if (info->range < unit->range) {
                        range = unit->range;
                    } else {
                        range = info->range;
                    }
                } else {
                    range = unit->range;
                }
                left = unit->x - range;
                top = unit->y - range;
                right = unit->x + range;
                bottom = unit->y + range;
                best_index = -1;
                best_distance = 0x7fffffff;
                actor = unit->world->actors;
                for (i = 0; i < unit->world->actor_count; actor++, i++) {
                    if ((actor->flags & 1) && !(actor->state_flags & 1) && !(actor->status & 0x310)
                        && left <= actor->x && right >= actor->x && top <= actor->y && bottom >= actor->y
                        && FUN_00405060(unit->world, unit->x, unit->y, actor->x, actor->y,
                                        unit->field_18 & ~0x90) == 1) {
                        dx = unit->x - actor->x;
                        if (dx < 0) {
                            dx = -dx;
                        }
                        dy = unit->y - actor->y;
                        if (dy < 0) {
                            dy = -dy;
                        }
                        if (dy <= dx) {
                            dx = dy;
                        }
                        if (dx < best_distance) {
                            best_distance = dx;
                            best_index = i;
                        }
                    }
                }
                if (best_index != -1) {
                    if (DAT_00453bb4 + 30000 < now) {
                        FUN_0040a680(unit->world, unit->sound_id, 0, &unit->sound_handle,
                                     unit->x, unit->y, 0);
                        DAT_00453bb4 = now;
                    }
                    FUN_00419a20(unit, 0x0c, best_index, 0);
                }
            }
        }
    }
}
