/* Header set affects compiler register allocation and loop latch shape. */
#include <windows.h>
#include <stdio.h>
#include "hexplore_types.h"

// @sym _DAT_004e5fe4 0x004e5fe4
// @sym _DAT_004e5f58 0x004e5f58

typedef struct Fun0041a9d0Item {
    u32 reserved_00;
    u32 amount;
    u32 extra;
    u16 item_id;
    u16 x;
    u16 y;
    u16 reserved_12;
} Fun0041a9d0Item;

typedef struct Fun0041a9d0ItemList {
    u8 reserved_00[0x38];
    Fun0041a9d0Item *items;
    s32 count;
} Fun0041a9d0ItemList;

typedef struct Fun0041a9d0Actor {
    u32 flags;
    u8 reserved_004[0x0c];
    s32 map_id;
    u8 reserved_014[0x1c8];
    Fun0041a9d0ItemList *ground_items;
    u8 reserved_1e0[0xd0];
    s32 x;
    s32 y;
    u8 reserved_2b8[0x04];
    s32 target_x;
    s32 target_y;
    u8 reserved_2c4[0xf8];
    s32 pending;
} Fun0041a9d0Actor;

extern s32 DAT_004e5fe4;
extern s32 DAT_004e5f58;

extern void FUN_00418910(Fun0041a9d0Actor *actor);
extern void FUN_00418490(Fun0041a9d0Actor *actor);
extern s32 FUN_0041c6c0(Fun0041a9d0Actor *actor, s32 item_id, u32 amount, u32 extra);
extern void FUN_00425a50(Fun0041a9d0ItemList *list, s32 index, s32 result);
extern void FUN_0041cb50(Fun0041a9d0Actor *actor);
extern void FUN_0040a650(s32 handle, s32 id);

// @hexplore 0x0041a9d0
// src: EXE 0x0041a9d0
void FUN_0041a9d0(Fun0041a9d0Actor *actor)
{
    s32 dy;
    s32 dx;
    s32 target_y;
    s32 target_x;
    u32 flags;
    s32 item_id;
    s32 i;
    u32 amount;
    Fun0041a9d0Item *item;
    s32 result;

    if (actor->pending != 0) {
        actor->pending = 0;
    }

    dy = actor->y;
    target_x = actor->target_x;
    dx = actor->x - target_x;
    if (dx < 0) {
        dx = -dx;
    }
    target_y = actor->target_y;
    dy -= target_y;
    if (dy < 0) {
        dy = -dy;
    }

    if (dx > 1 || dy > 1) {
        if ((actor->flags & 2) == 0) {
            FUN_00418490(actor);
        }
        return;
    }

    flags = actor->flags;
    if (flags & 2) {
        FUN_00418910(actor);
        return;
    }

    item_id = -1;
    item = actor->ground_items->items;
    for (i = 0; actor->ground_items->count > i; i++) {
        if (item->x == target_x && item->y == target_y && item->item_id != 0xffff) {
            item_id = item->item_id;
            amount = item->amount;
            break;
        }
        item++;
    }

    if (item_id == -1) {
        FUN_00418490(actor);
        return;
    }

    if (flags & 0x20) {
        FUN_00418490(actor);
        FUN_00418910(actor);
        return;
    }

    result = FUN_0041c6c0(actor, item_id, amount, item->extra);
    if (result != 0) {
        FUN_00425a50(actor->ground_items, i, result);
        FUN_00418910(actor);
        FUN_00418490(actor);
        FUN_0041cb50(actor);
        return;
    }

    FUN_00418910(actor);
    FUN_00418490(actor);
    if ((actor->flags & 8) && actor->map_id == DAT_004e5fe4) {
        FUN_0040a650(DAT_004e5f58, 4);
    }
}
