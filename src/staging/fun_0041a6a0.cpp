#include "hexplore_types.h"

typedef struct Fun0041a6a0Actor {
    u32 flags;
    u8 reserved_004[0x160];
} Fun0041a6a0Actor;

typedef struct Fun0041a6a0World {
    u8 reserved_00[0x6c];
    Fun0041a6a0Actor *actors;
} Fun0041a6a0World;

typedef struct Fun0041a6a0Unit {
    u32 flags;
    u8 reserved_004[0x04];
    s32 field_08;
    s32 kind;
    s32 owner;
    u8 reserved_014[0x1c8];
    Fun0041a6a0World *world;
    u8 reserved_1e0[0xdc];
    s32 actor_index;
    s32 field_2c0;
    u8 reserved_2c4[0x100];
    s32 sound_id;
    u8 mode;
    u8 busy;
    u8 step;
    u8 reserved_3cb[0x05];
} Fun0041a6a0Unit;

typedef struct Fun0041a6a0Step {
    u8 reserved_00[0x04];
    u16 type;
    u8 reserved_06[0x04];
    u16 sound_id;
} Fun0041a6a0Step;

typedef struct Fun0041a6a0Event {
    s32 in_use;
    s32 type;
    Fun0041a6a0World *source;
    s32 field_0c;
    s32 side;
    Fun0041a6a0World *target;
    s32 field_18;
    s32 value;
    s32 empty;
} Fun0041a6a0Event;

extern "C" {

extern Fun0041a6a0Unit DAT_0044e400[];
extern Fun0041a6a0Unit DAT_0044f340[];
extern s32 DAT_004e5f58;
extern s32 DAT_004e5fe4;

extern Fun0041a6a0Step *FUN_00404140(Fun0041a6a0Actor *actor, u8 *step);
extern void FUN_00418910(Fun0041a6a0Unit *unit);
extern void FUN_00418490(Fun0041a6a0Unit *unit);
extern void FUN_0041a9c0(Fun0041a6a0Unit *unit);
extern void FUN_00418a40(Fun0041a6a0Unit *unit);
extern void FUN_00401930(Fun0041a6a0Actor *actor);
extern void FUN_00401d80(Fun0041a6a0Actor *actor);
extern void FUN_00412b80(s32 sound_id);
extern void FUN_00412bd0(void);
extern Fun0041a6a0Event *FUN_0040e9b0(void);
extern void FUN_0040a650(s32 handle, s32 id);
extern void FUN_004169f0(s32 code);

static __inline void post_side_event(Fun0041a6a0Unit *unit, Fun0041a6a0Unit *other,
    s32 side, s32 empty)
{
    Fun0041a6a0Event *event = FUN_0040e9b0();

    event->type = 0x14;
    event->source = unit->world;
    event->field_0c = 1;
    event->side = side;
    event->target = unit->world;
    event->field_18 = 1;
    event->value = other->field_08;
    event->empty = empty;
    FUN_0040a650(DAT_004e5f58, 6);
}

// @hexplore 0x0041a6a0
// src: EXE 0x0041a6a0
void FUN_0041a6a0(Fun0041a6a0Unit *unit, s32 confirm)
{
    Fun0041a6a0Actor *actor;
    Fun0041a6a0Step *entry;
    Fun0041a6a0Unit *other;
    s32 side;
    s32 done;

    if (unit->flags & 0x20) {
        unit->flags |= 0x10;
        return;
    }
    unit->flags &= ~0x10;

    if (unit->field_2c0 == 1 && confirm == 0) {
        actor = unit->actor_index + unit->world->actors;
        entry = FUN_00404140(actor, &unit->step);
        if (entry == 0) {
            FUN_00418910(unit);
            FUN_00418490(unit);
            FUN_0041a9c0(unit);
            unit->busy = 0;
            unit->step = 0;
            if (unit->owner == DAT_004e5fe4) {
                FUN_00412bd0();
            }
        } else {
            unit->step++;
            unit->sound_id = entry->sound_id;
            if (entry->type == 1) {
                unit->mode = 1;
                FUN_00418a40(unit);
                FUN_00401930(actor);
            } else {
                unit->mode = 0;
                FUN_00401d80(actor);
                FUN_00418910(unit);
            }
            unit->busy = 1;
            if (unit->owner == DAT_004e5fe4) {
                FUN_00412b80(unit->sound_id);
            }
        }
    }

    if (unit->field_2c0 == 0) {
        done = 0;
        other = &DAT_0044f340[unit->actor_index];
        if (unit->step == 1) {
            done = 1;
        }
        if (unit->step == 2) {
            if (confirm == 1) {
                if (other->kind == 8) {
                    side = 0;
                } else if (other->kind == 4) {
                    side = 1;
                } else if (other->kind == 1) {
                    side = 2;
                } else if (other->kind == 2) {
                    side = 3;
                }
                post_side_event(unit, other, side, DAT_0044e400[side].flags == 0);
            }
            done = 1;
        }
        if (unit->step == 0) {
            if (other->kind == 8) {
                side = 0;
            } else if (other->kind == 4) {
                side = 1;
            } else if (other->kind == 1) {
                side = 2;
            } else if (other->kind == 2) {
                side = 3;
            } else {
                FUN_004169f0(0x12);
            }
            if (DAT_0044e400[side].flags == 0) {
                unit->sound_id = 0x1f6;
                unit->mode = 3;
                unit->busy = 1;
                unit->step = 2;
            } else if (unit->kind != other->kind) {
                unit->sound_id = 0x1f4;
                unit->mode = 3;
                unit->busy = 1;
                unit->step = 1;
            } else {
                unit->sound_id = 0x1f5;
                unit->mode = 3;
                unit->busy = 1;
                unit->step = 2;
            }
            if (unit->owner == DAT_004e5fe4) {
                FUN_00412b80(unit->sound_id);
            }
        }
        if (done == 1) {
            FUN_00418910(unit);
            FUN_00418490(unit);
            FUN_0041a9c0(unit);
            unit->step = 0;
            unit->busy = 0;
            unit->sound_id = 0;
            other->flags &= ~0x400;
            FUN_00418910(other);
            FUN_00412bd0();
        }
    }
}

}
