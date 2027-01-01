#include "hexplore_types.h"

typedef struct Fun0041a5c0Entry {
    u32 flags;
    u8 reserved_004[0x3cc];
} Fun0041a5c0Entry;

typedef struct Fun0041a5c0Actor {
    u32 flags;
    u8 reserved_004[0x160];
} Fun0041a5c0Actor;

typedef struct Fun0041a5c0World {
    u8 reserved_00[0x6c];
    Fun0041a5c0Actor *actors;
} Fun0041a5c0World;

typedef struct Fun0041a5c0Object {
    u32 flags;
    u8 reserved_004[0x0c];
    s32 field_10;
    u8 reserved_014[0x1c8];
    Fun0041a5c0World *world;
    u8 reserved_1e0[0xdc];
    s32 actor_index;
    s32 field_2c0;
} Fun0041a5c0Object;

extern Fun0041a5c0Entry DAT_0044e400[];
extern Fun0041a5c0Entry DAT_0044f340[];

extern s32 FUN_00419900(s32 first, s32 second, s32 value);
extern void FUN_0041a9c0(Fun0041a5c0Object *obj);
extern void FUN_00418910(Fun0041a5c0Object *obj);
extern void FUN_00418490(Fun0041a5c0Object *obj);

// @hexplore 0x0041a5c0
// src: EXE 0x0041a5c0
void FUN_0041a5c0(Fun0041a5c0Object *obj)
{
    if (!(obj->flags & 8)) {
        if (!(DAT_0044e400[FUN_00419900(0, 8, obj->field_10)].flags & 0x400)) {
            FUN_0041a9c0(obj);
        }
        return;
    }

    if (obj->field_2c0 == 1) {
        if (!(obj->world->actors[obj->actor_index].flags & 0x100)) {
            FUN_0041a9c0(obj);
            FUN_00418910(obj);
            FUN_00418490(obj);
        }
    }

    if (obj->field_2c0 == 0) {
        if (!(DAT_0044f340[obj->actor_index].flags & 0x400)) {
            FUN_0041a9c0(obj);
            FUN_00418910(obj);
            FUN_00418490(obj);
        }
    }
}
