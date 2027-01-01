#include "hexplore_types.h"

struct Fun00419b00Unit {
    u32 flags;
    u8 reserved_004[0x0c];
    s32 field_10;
    u8 reserved_014[0x1c8];
    s32 map;
    u8 reserved_1e0[0x10];
    u32 field_1f0;
    u8 reserved_1f4[0xc4];
    s32 state;
    s32 target_index;
    u8 reserved_2c0[0x04];
    s32 step_time;
    u8 reserved_2c8[0x04];
    s32 timer_2cc;
    s32 timer_2d0;
    s32 timer_2d4;
};

extern s32 FUN_00416d70(void);
extern void FUN_00418490(struct Fun00419b00Unit *unit);
extern void FUN_00418910(struct Fun00419b00Unit *unit);
extern s32 FUN_00419900(s32 map, u32 flag_mask, s32 key);
extern void FUN_00419ce0(struct Fun00419b00Unit *unit);
extern void FUN_00419ee0(struct Fun00419b00Unit *unit);
extern void FUN_0041a1b0(struct Fun00419b00Unit *unit);
extern void FUN_0041a5c0(struct Fun00419b00Unit *unit);
extern void FUN_0041a9d0(struct Fun00419b00Unit *unit);
extern void FUN_0041ab70(struct Fun00419b00Unit *unit);
extern void FUN_0041af70(struct Fun00419b00Unit *unit);
extern void FUN_0041b010(struct Fun00419b00Unit *unit);
extern void FUN_0041b540(struct Fun00419b00Unit *unit);
extern void FUN_0041bb90(struct Fun00419b00Unit *unit);

// @hexplore 0x00419b00
// src: EXE 0x00419b00
void FUN_00419b00(struct Fun00419b00Unit *unit)
{
    s32 now = FUN_00416d70();

    unit->field_1f0 &= ~4;
    if ((unit->flags & 0x20000) && unit->timer_2cc <= now) {
        unit->flags &= ~0x20000;
    }
    if ((unit->flags & 0x40000) && unit->timer_2d0 <= now) {
        unit->flags &= ~0x40000;
    }
    if ((unit->flags & 0x80000) && unit->timer_2d4 <= now) {
        unit->flags &= ~0x80000;
    }
    switch (unit->state) {
    case 0:
        FUN_0041bb90(unit);
        break;
    case 1:
        FUN_0041a9d0(unit);
        break;
    case 2:
        FUN_0041af70(unit);
        break;
    case 3:
        FUN_0041ab70(unit);
        break;
    case 4:
        FUN_0041b010(unit);
        break;
    case 10:
    case 11:
    case 12:
        FUN_0041b540(unit);
        break;
    case 13:
        if (!(unit->flags & 2)) {
            FUN_00418490(unit);
        }
        break;
    case 15:
        FUN_0041a1b0(unit);
        break;
    case 16:
        FUN_0041a5c0(unit);
        break;
    case 19:
        if (unit->step_time + 2000 < now) {
            s32 saved_flags = unit->target_index;
            FUN_00418490(unit);
            unit->flags = 0x1201;
            if (FUN_00419900(unit->map, 8, unit->field_10) == -1) {
                unit->flags |= saved_flags;
            }
            FUN_00418910(unit);
        }
        break;
    case 23:
        FUN_00419ee0(unit);
        break;
    case 24:
        FUN_00419ce0(unit);
        break;
    case 25:
        if (unit->step_time + 1700 < now) {
            unit->flags &= ~0x10;
            FUN_00418490(unit);
        }
        break;
    }
}
