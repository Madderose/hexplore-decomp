#include "hexplore_types.h"

typedef struct Fun0041bdb0Actor {
    u32 flags;
    u8 reserved_004[0x04];
    s32 field_08;
    u8 reserved_00c[0x130];
    s32 x;
    s32 y;
    u8 reserved_144[0x20];
} Fun0041bdb0Actor;

typedef struct Fun0041bdb0World {
    u8 reserved_00[0x6c];
    Fun0041bdb0Actor *actors;
} Fun0041bdb0World;

typedef struct Fun0041bdb0Item {
    u8 reserved_00[0x04];
    s32 record_index;
} Fun0041bdb0Item;

typedef struct Fun0041bdb0Unit {
    u32 flags;
    u8 reserved_004[0x0c];
    s32 field_10;
    u8 reserved_014[0x04];
    u32 field_18;
    u8 reserved_01c[0x1c0];
    Fun0041bdb0World *world;
    u8 reserved_1e0[0xd0];
    s32 x;
    s32 y;
    s32 action;
    s32 actor_index;
    s32 field_2c0;
    u8 reserved_2c4[0x94];
    Fun0041bdb0Item *item;
    u8 reserved_35c[0x74];
} Fun0041bdb0Unit;

typedef struct Fun0041bdb0Record {
    s32 type_index;
    u8 reserved_04[0x38];
} Fun0041bdb0Record;

typedef struct Fun0041bdb0TypeInfo {
    u32 flags;
    u8 reserved_04[0x04];
    s32 range;
    u8 reserved_0c[0x54];
} Fun0041bdb0TypeInfo;

extern Fun0041bdb0Unit DAT_0044e400[4];
extern Fun0041bdb0Record DAT_004d7104[];
extern Fun0041bdb0TypeInfo DAT_004401a8[];

extern s32 FUN_00405060(Fun0041bdb0World *world, s32 from_x, s32 from_y, s32 to_x, s32 to_y, u32 flags);
extern void FUN_00419a20(Fun0041bdb0Unit *unit, s32 code, s32 arg1, s32 arg2);

// @hexplore 0x0041bdb0
// src: EXE 0x0041bdb0
void FUN_0041bdb0(Fun0041bdb0Unit *target)
{
    Fun0041bdb0Unit *unit = DAT_0044e400;
    s32 i;

    for (i = 4; i != 0; unit++, i--) {
        if ((unit->flags & 1) && unit->world == target->world && unit->field_10 == target->field_10 &&
            unit->action == 0 && unit->item != 0 && (target->action == 0x0a || target->action == 0x0c) &&
            target->field_2c0 == 0) {
            Fun0041bdb0TypeInfo *info = &DAT_004401a8[DAT_004d7104[unit->item->record_index].type_index];

            if (!(info->flags & 0x10)) {
                Fun0041bdb0Actor *actor = &target->world->actors[target->actor_index];

                if (actor->flags & 1) {
                    s32 dx = unit->x - actor->x;
                    s32 dy;

                    if (dx < 0) {
                        dx = -dx;
                    }
                    dy = unit->y - actor->y;
                    if (dy < 0) {
                        dy = -dy;
                    }
                    if (dx <= dy) {
                        dx = dy;
                    }
                    if (info->range >= dx &&
                        FUN_00405060(unit->world, unit->x, unit->y, actor->x, actor->y,
                                     unit->field_18 & ~0x90) == 1) {
                        FUN_00419a20(unit, 0x0c, actor->field_08, 0);
                    }
                }
            }
        }
    }
}
