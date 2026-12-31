#include "hexplore_types.h"

struct Fun00417a10Unit {
    u32 flags;
    u32 flags_004;
    u8 reserved_008[0x10];
    u32 applied_bits;
    u8 reserved_01c[0x08];
    s32 total;
    u8 reserved_028[0x42];
    s16 bonus_06a;
    s16 bonus_06c;
    s16 bonus_06e;
    s16 bonus_070;
    s16 bonus_072;
};

static __inline void toggle_unit_bonus(struct Fun00417a10Unit* unit, s32 mode, u32 mask, const s16* bonus)
{
    if (mode == 0 && !(unit->applied_bits & mask)) {
        unit->total += *bonus;
        unit->applied_bits |= mask;
    }
    if (mode == 1 && (unit->applied_bits & mask)) {
        unit->total -= *bonus;
        unit->applied_bits &= ~mask;
    }
}

// @hexplore 0x00417a10
// src: EXE 0x00417a10
extern "C" void FUN_00417a10(struct Fun00417a10Unit* unit, s32 mode, u32 bonus_kind)
{
    s16* bonus;
    u32 mask;

    if (!unit->flags || ((unit->flags & 1) && (unit->flags_004 & 1))) {
        return;
    }

    switch (bonus_kind) {
    case 0:
        mask = 0x20;
        bonus = &unit->bonus_06a;
        break;
    case 1:
        mask = 0x40;
        bonus = &unit->bonus_06c;
        break;
    case 2:
        mask = 0x80;
        bonus = &unit->bonus_06e;
        break;
    case 3:
        mask = 0x100;
        bonus = &unit->bonus_070;
        break;
    case 4:
        mask = 0x200;
        bonus = &unit->bonus_072;
        break;
    default:
        return;
    }

    toggle_unit_bonus(unit, mode, mask, bonus);
}
