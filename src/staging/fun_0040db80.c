#include "hexplore_types.h"

typedef struct Fun0040db80Unit {
    u8 unknown_00[0x81];
    u8 tile_x;
    u8 tile_y;
    u8 unknown_83[5];
} Fun0040db80Unit;

typedef struct Fun0040db80Object {
    u8 unknown_000[0x13c];
    s32 tile_x;
    s32 tile_y;
    u8 unknown_144[0x20];
} Fun0040db80Object;

typedef struct Fun0040db80World {
    u8 unknown_00[0x50];
    Fun0040db80Unit *units;
    u8 unknown_54[0x18];
    Fun0040db80Object *objects;
} Fun0040db80World;

typedef struct Fun0040db80Actor {
    u8 unknown_00[0x08];
    Fun0040db80World *world;
    s32 source_kind;
    s32 source_index;
    Fun0040db80World *target_world;
    s32 target_kind;
    s32 target_index;
    s32 record_index;
    s32 field_24;
    s32 target_x;
    s32 target_y;
} Fun0040db80Actor;

typedef struct Fun0040db80Record {
    u8 unknown_00[0x0c];
    u32 flags;
    u8 unknown_10[0x0c];
    s32 type_index;
    u8 unknown_20[0x1c];
} Fun0040db80Record;

typedef struct Fun0040db80TypeInfo {
    u32 flags;
    u8 unknown_04[0x5c];
} Fun0040db80TypeInfo;

extern Fun0040db80Record DAT_004d70e8[];
extern Fun0040db80TypeInfo DAT_004401a8[];

extern s32 FUN_00415c20(s32 delta_x, s32 delta_y, s32 scale);
extern void FUN_0040e090(Fun0040db80World *world, s32 type_index, s32 value, u32 flags,
                         s32 from_x, s32 from_y, s32 to_x, s32 to_y, s32 direction,
                         s32 arg9, s32 arg10, s32 arg11, s32 arg12);

// @hexplore 0x0040db80
// src: EXE 0x0040db80
void FUN_0040db80(Fun0040db80Actor *actor)
{
    Fun0040db80Record *record;
    Fun0040db80TypeInfo *info;
    Fun0040db80Unit *unit;
    Fun0040db80Object *object;
    s32 from_x;
    s32 from_y;
    s32 to_x;
    s32 to_y;
    s32 direction;

    record = &DAT_004d70e8[actor->record_index];
    if (record->flags & 2) {
        info = &DAT_004401a8[record->type_index];
        if (actor->world == actor->target_world && !(info->flags & 0x10) && !(info->flags & 8)) {
            switch (actor->source_kind) {
            case 4:
                unit = &actor->world->units[actor->source_index];
                from_x = unit->tile_x;
                from_y = unit->tile_y;
                break;
            case 7:
                object = &actor->world->objects[actor->source_index];
                from_x = object->tile_x;
                from_y = object->tile_y;
                break;
            default:
                return;
            }
            switch (actor->target_kind) {
            case 0:
                to_x = actor->target_x;
                to_y = actor->target_y;
                break;
            case 4:
                unit = &actor->target_world->units[actor->target_index];
                to_x = unit->tile_x;
                to_y = unit->tile_y;
                break;
            case 7:
                object = &actor->target_world->objects[actor->target_index];
                to_x = object->tile_x;
                to_y = object->tile_y;
                break;
            default:
                return;
            }
            direction = FUN_00415c20((to_x - from_x) << 4, (to_y - from_y) << 4, 0x800);
            FUN_0040e090(actor->world, record->type_index, actor->field_24, 0x20000000,
                         from_x, from_y, to_x, to_y, direction, 0, 0, 0, 0);
        }
    }
}
