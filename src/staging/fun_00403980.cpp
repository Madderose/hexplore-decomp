/* <string.h> is otherwise unused: it gives the MSVC 4.1 symbol-table order that
   matches the registers used by the inlined distance helper. */
#include <string.h>

#include "hexplore_types.h"

struct Fun00403980World;

struct Fun00403980Record {
    u32 flags;
    u8 reserved_004[0x1d8];
    struct Fun00403980World *world;
    u8 reserved_1e0[0xd0];
    s32 x;
    s32 y;
    u8 reserved_2b8[0x118];
};

struct Fun00403980Unit {
    u32 state;
    u32 flags;
    s32 id;
    u8 reserved_00c[0x20];
    u32 traits;
    u8 reserved_030[0x04];
    u32 damage_mask;
    u8 reserved_038[0x14];
    s32 health;
    u8 reserved_050[0x04];
    s32 action;
    s32 action_time;
    s32 action_duration;
    s32 target;
    s32 alert_sound;
    s32 trait_sound;
    u8 reserved_06c[0x04];
    u8 sound_handle[0x04];
    struct Fun00403980World *world;
    u8 reserved_078[0x0c];
    u32 flags_84;
    u8 reserved_088[0xb4];
    s32 x;
    s32 y;
    u8 reserved_144[0x18];
    s16 drop_a;
    s16 drop_b;
    u8 drop_a_count;
    u8 drop_b_count;
};

struct Fun00403980Weapon {
    u32 flags;
    u8 reserved_04[0x3c];
    s32 stun_seconds;
    s32 stun_scale;
};

struct Fun00403980Event {
    s32 in_use;
    s32 type;
    struct Fun00403980World *world;
    s32 field_0c;
    s32 field_10;
    struct Fun00403980World *target;
    s32 args[7];
};

extern "C" struct Fun00403980Record DAT_0044e400[];
extern "C" s32 DAT_004e5db4;
extern "C" s32 DAT_004e5f58;

extern "C" s32 FUN_00416d70(void);
extern "C" void FUN_0040a680(struct Fun00403980World *world, s32 bank, s32 sound, void *handle,
                         s32 x, s32 y, s32 flags);
extern "C" void FUN_00403ce0(struct Fun00403980Unit *unit);
extern "C" void FUN_00401b50(struct Fun00403980Unit *unit);
extern "C" struct Fun00403980Event *FUN_0040e9b0(void);

static __inline s32 Fun00403980Distance(struct Fun00403980Unit *unit,
                                        struct Fun00403980Record *other)
{
    s32 dx = unit->x - other->x;
    s32 dy;

    if (dx < 0) {
        dx = -dx;
    }
    dy = unit->y - other->y;
    if (dy < 0) {
        dy = -dy;
    }
    if (dy <= dx) {
        dx = dy;
    }
    return dx;
}

// @hexplore 0x00403980
// src: EXE 0x00403980
extern "C" s32 FUN_00403980(struct Fun00403980Unit *unit, u32 attacker, s32 damage, u32 damage_type,
                 struct Fun00403980Weapon *weapon)
{
    struct Fun00403980Record *current;
    s32 hurt = 0;
    s32 now;
    s32 index;

    now = FUN_00416d70();
    if (!(unit->flags & 1) && !(unit->state & 0x200)) {
        if (unit->action == 1 && !(unit->flags & 0x400)) {
            if ((unit->flags & 0x1000) && (attacker & 0x80000000) && unit->target != -1) {
                index = attacker & 0x3ffffff;
                if (index != -1 && (DAT_0044e400[index].flags & 1)
                    && DAT_0044e400[index].world == unit->world
                    && !(DAT_0044e400[index].flags & 0x8000) && index != unit->target) {
                    current = &DAT_0044e400[unit->target];

                    if (Fun00403980Distance(unit, current)
                        > Fun00403980Distance(unit, &DAT_0044e400[index])) {
                        unit->target = index;
                        unit->action = 1;
                        unit->action_time = now;
                    }
                }
            }
        } else if (attacker & 0x80000000) {
            index = attacker & 0x3ffffff;
            if (index != -1 && !(DAT_0044e400[index].flags & 0x8000)
                && (DAT_0044e400[index].flags & 1) && DAT_0044e400[index].world == unit->world) {
                if (!(unit->traits & 2)) {
                    if (unit->alert_sound != -1 && unit->target == -1) {
                        FUN_0040a680(unit->world, DAT_004e5db4, unit->alert_sound,
                                     unit->sound_handle, unit->x, unit->y, 0);
                    }
                } else if (unit->trait_sound != -1) {
                    FUN_0040a680(unit->world, DAT_004e5db4, unit->trait_sound, unit->sound_handle,
                                 unit->x, unit->y, 0);
                }
                unit->target = index;
                unit->action_time = now;
                unit->action = 1;
                FUN_00403ce0(unit);
            }
        }
    }
    if (damage_type & unit->damage_mask) {
        if (damage > 0) {
            hurt = 1;
        }
        unit->health -= damage;
        if (weapon && !(unit->flags & 2) && (weapon->flags & 0x4000)) {
            unit->state |= 0x200;
            unit->action_time = now;
            unit->action = 0xb;
            unit->action_duration = weapon->stun_seconds * weapon->stun_scale * 100;
            unit->target = -1;
        }
        if (hurt == 1 && unit->action == 1) {
            unit->action_time = now;
        }
        if (unit->health <= 0) {
            FUN_00401b50(unit);
            if (unit->drop_a != -1 || unit->drop_b != -1) {
                struct Fun00403980Event *event = FUN_0040e9b0();

                event->type = 8;
                event->world = unit->world;
                event->field_0c = 7;
                event->field_10 = unit->id;
                event->target = unit->world;
                event->args[0] = 7;
                event->args[1] = unit->id;
                event->args[2] = 0;
                if (unit->drop_a != -1) {
                    event->args[3] = unit->drop_a;
                    event->args[4] = unit->drop_a_count;
                }
                if (unit->drop_b != -1) {
                    event->args[5] = unit->drop_b;
                    event->args[6] = unit->drop_b_count;
                }
            }
        }
    } else {
        FUN_0040a680(unit->world, DAT_004e5f58, 7, unit->sound_handle, unit->x, unit->y, 0);
    }
    if (hurt == 1) {
        unit->flags_84 |= 2;
    }
    return hurt;
}
