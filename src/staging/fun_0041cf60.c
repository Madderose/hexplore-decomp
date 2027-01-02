/* Nothing from stdio.h is called; MSVC 4.1 needs its symbol-table context to
 * allocate the registers of the last two slot/entry loops. */
#include <stdio.h>

#include "hexplore_types.h"

typedef struct Fun0041cf60Sheet Fun0041cf60Sheet;
typedef struct Fun0041cf60Font Fun0041cf60Font;
typedef struct Fun0041cf60Slot Fun0041cf60Slot;
typedef struct Fun0041cf60Entry Fun0041cf60Entry;
typedef struct Fun0041cf60Hero Fun0041cf60Hero;
typedef struct Fun0041cf60Kind Fun0041cf60Kind;
typedef struct Fun0041cf60Spell Fun0041cf60Spell;

struct Fun0041cf60Sheet {
    s32 left;
    s32 top;
};

struct Fun0041cf60Font {
    u8 unknown_00[0x0c];
    s32 color;
    u8 unknown_10[0x20];
};

struct Fun0041cf60Slot {
    s32 used;
    s32 type;
    s32 value;
    s32 count;
};

struct Fun0041cf60Entry {
    s32 type;
    s32 count;
    s32 ammo;
};

struct Fun0041cf60Hero {
    u32 flags;
    u8 unknown_004[0x08];
    u32 job;
    u8 unknown_010[0x148];
    s32 mana_max[10];
    s32 xp_table[15];
    s32 xp;
    s32 level;
    s32 level_limit;
    s32 mana;
    u8 unknown_1cc[0x54];
    Fun0041cf60Sheet *portrait;
    u8 unknown_224[0x98];
    s32 ride_unit;
    s32 ride_state;
    u8 unknown_2c4[0x14];
    Fun0041cf60Slot slots[8];
    s32 unknown_358;
    Fun0041cf60Entry entries[8];
    Fun0041cf60Entry *selected;
    u8 unknown_3c0[0x0a];
    u8 ride_kind;
    u8 unknown_3cb[0x05];
};

struct Fun0041cf60Kind {
    u8 unknown_00[0x04];
    s32 icon;
    u8 unknown_08[0x04];
    u32 flags;
    u8 unknown_10[0x0c];
    s32 spell;
    u8 unknown_20[0x08];
    s32 ammo;
    s32 duration;
    u8 unknown_30[0x04];
    s32 cooldown;
    u8 unknown_38[0x04];
};

struct Fun0041cf60Spell {
    u8 unknown_00[0x14];
    s32 power[11];
    s32 scale;
    u8 unknown_44[0x0c];
    s32 linked_kind;
    u8 unknown_54[0x0c];
};

extern Fun0041cf60Sheet *DAT_0044ba88;
extern Fun0041cf60Sheet *DAT_004d70e0;
// @sym _DAT_004d70e8 0x004d70e8
extern Fun0041cf60Kind DAT_004d70e8[];
extern Fun0041cf60Spell DAT_004401a8[];
extern Fun0041cf60Hero DAT_0044e400[];
extern Fun0041cf60Hero DAT_0044f340[];
extern s32 DAT_0044e130;
extern s32 DAT_0044e134;
extern s32 DAT_004e5f74;
extern s32 DAT_004e5fe4;
extern char DAT_00453bf4[];
extern Fun0041cf60Font DAT_005759e0;
extern Fun0041cf60Font DAT_00575a10;
extern Fun0041cf60Font DAT_00575a40;

extern s32 FUN_00419900(s32 expected_id, u32 flag_mask, s32 expected_key);
extern void FUN_0041f940(Fun0041cf60Sheet *sheet, s32 index, void *target, s32 x, s32 y);
extern s32 FUN_00416d50(void);
extern s32 FUN_00416e00(void);
extern int FUN_0042b370(char *buffer, const char *format, ...);
extern void FUN_004164c0(const Fun0041cf60Font *font, const char *text, s32 align, void *target,
                         s32 x, s32 y);

// @hexplore 0x0041cf60
// src: EXE 0x0041cf60
void FUN_0041cf60(void *target, s32 id)
{
    char text[0x20];
    Fun0041cf60Hero *hero;
    Fun0041cf60Slot *slot;
    Fun0041cf60Entry *entry;
    Fun0041cf60Spell *spell;
    s32 index;
    s32 y;
    s32 i;
    s32 x;
    s32 now;
    s32 empty;
    s32 show;
    s32 total;
    s32 amount;
    s32 need;
    s32 fill;
    s32 color;
    s32 number;

    index = FUN_00419900(id, 8, DAT_004e5fe4);
    if (index == -1) {
        return;
    }
    hero = &DAT_0044e400[index];
    if ((hero->flags & 0x400) && hero->ride_state == 0) {
        Fun0041cf60Hero *mount = &DAT_0044f340[hero->ride_unit];

        if (hero->ride_kind == 2) {
            if (DAT_004e5f74 == 0) {
                FUN_0041f940(DAT_0044ba88, 0x28, target, 0xe6, 0x12c);
            }
        }
        hero = mount;
    }

    x = 0;
    now = FUN_00416d50();
    slot = hero->slots;
    y = 0x186;
    if (hero->job & 8) {
        empty = 0x3a;
    }
    if (hero->job & 1) {
        empty = 0x4a;
    }
    if (hero->job & 4) {
        empty = 0x42;
    }
    if (hero->job & 2) {
        empty = 0x52;
    }

    for (i = 0; i < 8; slot++, i++) {
        if (slot->used != 0) {
            FUN_0041f940(DAT_004d70e0, DAT_004d70e8[slot->type].icon, target, x, y);
            if ((DAT_004d70e8[slot->type].flags & 0x180) == 0x180) {
                FUN_0041f940(DAT_0044ba88, 0x23, target, x, y);
            } else if (DAT_004d70e8[slot->type].flags & 0x80) {
                FUN_0041f940(DAT_0044ba88, 0x1f, target, x, y);
            } else if (DAT_004d70e8[slot->type].flags & 0x100) {
                FUN_0041f940(DAT_0044ba88, 0x22, target, x, y);
            }
        } else {
            FUN_0041f940(DAT_0044ba88, i + empty, target, x, y);
        }
        if (slot->used & 2) {
            if (DAT_004d70e8[slot->type].flags & 8) {
                FUN_0041f940(DAT_0044ba88, 0xd, target, x, y);
            } else {
                FUN_0041f940(DAT_0044ba88, 0xc, target, x, y);
            }
        }
        if (slot->used != 0) {
            if (DAT_004d70e8[slot->type].flags & 8) {
                amount = slot->value * 40 / DAT_004d70e8[slot->type].duration;
                if (amount >= 0x28) {
                    amount = 0x28;
                }
                DAT_0044ba88->left = y - amount + 0x2a;
                FUN_0041f940(DAT_0044ba88, 0x10, target, x, y);
                DAT_0044ba88->left = DAT_0044e130;
            } else {
                show = 1;
                if ((hero->flags & 0x20000) && (FUN_00416e00() & 2)) {
                    show = 0;
                }
                if (show == 1) {
                    if (DAT_004d70e8[slot->type].cooldown * 100 < now - slot->value) {
                        amount = 0x28;
                    } else {
                        amount = (now - slot->value) * 40
                                 / (DAT_004d70e8[slot->type].cooldown * 100);
                    }
                    if (amount > 0x28) {
                        amount = 0x28;
                    }
                    DAT_0044ba88->left = y - amount + 0x2a;
                    FUN_0041f940(DAT_0044ba88, 0xe, target, x, y);
                    DAT_0044ba88->left = DAT_0044e130;
                }
            }
        }
        x += 0x35;
        if (i == 3) {
            x = 0;
            y += 0x2d;
        }
    }

    x = 0x1be;
    y = 0x186;
    entry = hero->entries;
    for (i = 0; i < 8; entry++, i++) {
        if (entry->count != 0) {
            FUN_0041f940(DAT_004d70e0, DAT_004d70e8[entry->type].icon, target, x, y);
            if (hero->selected == entry) {
                FUN_0041f940(DAT_0044ba88, 3, target, x, y);
            }
            if (DAT_004d70e8[entry->type].flags & 0xa) {
                if ((DAT_004d70e8[entry->type].flags & 0x180) == 0x180) {
                    FUN_0041f940(DAT_0044ba88, 0x23, target, x, y);
                } else if (DAT_004d70e8[entry->type].flags & 0x80) {
                    FUN_0041f940(DAT_0044ba88, 0x1f, target, x, y);
                } else if (DAT_004d70e8[entry->type].flags & 0x100) {
                    FUN_0041f940(DAT_0044ba88, 0x22, target, x, y);
                }
            }
        }
        x += 0x31;
        if (i == 3) {
            x = 0x1be;
            y += 0x2d;
        }
    }

    fill = 0x40 - (hero->mana << 6) / hero->mana_max[hero->level];
    if (fill > 0) {
        fill += 0x19e;
        DAT_0044ba88->top = fill;
        FUN_0041f940(DAT_0044ba88, 0x12, target, 0xf4, 0x19e);
        DAT_0044ba88->top = DAT_0044e134;
        DAT_0044ba88->left = fill;
    }
    FUN_0041f940(DAT_0044ba88, 0x13, target, 0xf4, 0x19e);
    DAT_0044ba88->left = DAT_0044e130;

    if (hero->level_limit == 1) {
        need = hero->xp_table[1];
    } else {
        need = hero->xp_table[hero->level_limit] - hero->xp_table[hero->level_limit - 1];
    }
    if (hero->level == hero->level_limit) {
        fill = 0x40;
    } else if (hero->level_limit == 1) {
        fill = (hero->xp << 6) / hero->xp_table[1];
    } else {
        fill = ((hero->xp - hero->xp_table[hero->level_limit - 1]) << 6) / need;
    }
    fill = 0x40 - fill;
    if (fill > 0) {
        fill += 0x19e;
        DAT_0044ba88->top = fill;
        FUN_0041f940(DAT_0044ba88, 0x20, target, 0x182, 0x19e);
        DAT_0044ba88->top = DAT_0044e134;
        DAT_0044ba88->left = fill;
    }
    FUN_0041f940(DAT_0044ba88, 0x21, target, 0x182, 0x19e);
    DAT_0044ba88->left = DAT_0044e130;

    FUN_0041f940(hero->portrait, 1, target, 0x106, 0x194);
    FUN_0041f940(DAT_0044ba88, hero->level + 0x14, target, 0x139, 0x1ce);
    FUN_0041f940(DAT_0044ba88,
                 hero->level == hero->level_limit ? hero->level_limit + 0x14
                                                  : hero->level_limit + 0x29,
                 target, 0x180, 0x18b);

    x = 0;
    slot = hero->slots;
    y = 0x186;
    for (i = 0; i < 8; slot++, i++) {
        if (slot->used != 0) {
            if (!(DAT_004d70e8[slot->type].flags & 8)) {
                if (DAT_004d70e8[slot->type].flags & 0x400) {
                    number = DAT_004d70e8[DAT_004401a8[DAT_004d70e8[slot->type].spell]
                                              .linked_kind]
                                 .spell;
                } else {
                    number = DAT_004d70e8[slot->type].spell;
                }
                spell = &DAT_004401a8[number];
                amount = spell->power[hero->level] * spell->scale;
                total = spell->power[hero->level + 1] * spell->scale;
                if (hero->level_limit == hero->level) {
                    fill = 0;
                } else {
                    if (hero->level == 0) {
                        need = 0;
                    } else {
                        need = hero->xp_table[hero->level];
                    }
                    fill = (hero->xp - need) * (total - amount)
                           / (hero->xp_table[hero->level + 1] - need);
                }
                amount += fill;
                if (hero->flags & 0x40000) {
                    if (FUN_00416e00() & 2) {
                        amount *= 2;
                    } else {
                        amount = 0;
                    }
                }
                if (amount != 0) {
                    if (amount > 0) {
                        FUN_0042b370(text, DAT_00453bf4, amount);
                        FUN_004164c0(&DAT_00575a40, text, 0, target, x + 3, y + 1);
                    } else {
                        FUN_0042b370(text, DAT_00453bf4, -amount);
                        FUN_004164c0(&DAT_00575a10, text, 0, target, x + 3, y + 1);
                    }
                }
                if (DAT_004d70e8[slot->type].ammo != -1) {
                    FUN_0042b370(text, DAT_00453bf4, slot->count);
                    FUN_004164c0(&DAT_005759e0, text, 0, target, x + 3, y + 0x20);
                }
            }
        }
        x += 0x35;
        if (i == 3) {
            x = 0;
            y += 0x2d;
        }
    }

    x = 0x1be;
    entry = hero->entries;
    y = 0x186;
    for (i = 0; i < 8; entry++, i++) {
        if (entry->count > 0) {
            if (entry->count >= 2) {
                FUN_0042b370(text, DAT_00453bf4, entry->count);
                FUN_004164c0(&DAT_005759e0, text, 0, target, x + 4, y + 1);
            }
            if ((DAT_004d70e8[entry->type].flags & 2)
                && DAT_004d70e8[entry->type].ammo != -1) {
                FUN_0042b370(text, DAT_00453bf4, entry->ammo);
                FUN_004164c0(&DAT_005759e0, text, 0, target, x + 3, y + 0x20);
            }
        }
        x += 0x31;
        if (i == 3) {
            x = 0x1be;
            y += 0x2d;
        }
    }

    FUN_0042b370(text, DAT_00453bf4, 0);
    color = DAT_00575a10.color;
    DAT_00575a10.color = 0xf3;
    FUN_004164c0(&DAT_00575a10, text, 2, target, 0, 0x1d7);
    FUN_0042b370(text, DAT_00453bf4, hero->mana_max[hero->level]);
    FUN_004164c0(&DAT_00575a10, text, 2, target, 0, 0x199);
    DAT_00575a10.color = color;
    FUN_0042b370(text, DAT_00453bf4,
                 hero->level_limit == 1 ? 0 : hero->xp_table[hero->level_limit - 1]);
    FUN_004164c0(&DAT_00575a40, text, 0, target, 0x193, 0x1d7);
    FUN_0042b370(text, DAT_00453bf4, hero->xp_table[hero->level_limit]);
    FUN_004164c0(&DAT_00575a40, text, 0, target, 0x193, 0x199);
}
