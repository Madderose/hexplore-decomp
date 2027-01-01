#include "hexplore_types.h"

struct Fun00425a50Item {
    u8 reserved_00[0x04];
    s32 field_04;
    s32 field_08;
    u16 type;
    u16 x;
    u16 y;
    u8 reserved_12[0x02];
};

struct Fun00425a50Cell {
    u8 reserved_00[0x0c];
    u32 flags;
    u8 reserved_10[0x78];
};

struct Fun00425a50World {
    u8 reserved_00[0x38];
    struct Fun00425a50Item *items;
    u8 reserved_3c[0x14];
    struct Fun00425a50Cell *cells;
};

struct Fun00425a50Type {
    u32 flags;
    u8 reserved_04[0x38];
};

struct Fun00425a50Amount {
    s32 amount;
    u8 reserved_04[0x38];
};

extern struct Fun00425a50Type DAT_004d70f4[];
extern struct Fun00425a50Amount DAT_004d7100[];
extern void FUN_00409990(struct Fun00425a50World *world, s32 x, s32 y, s32 *kind, s32 *cell_index);
extern void FUN_00417900(struct Fun00425a50World *world, struct Fun00425a50Cell *cell, s32 amount,
                         s32 x, s32 y);

// @hexplore 0x00425a50
// src: EXE 0x00425a50
void FUN_00425a50(struct Fun00425a50World *world, s32 index, s32 damage)
{
    struct Fun00425a50Item *item = &world->items[index];
    s32 kind;
    s32 cell_index;

    if (item->type != 0xffff && !(DAT_004d70f4[item->type].flags & 0x20)) {
        FUN_00409990(world, item->x, item->y, &kind, &cell_index);
        if (kind & 2) {
            struct Fun00425a50Cell *cell = &world->cells[cell_index];

            if (!(cell->flags & 0x4000)) {
                FUN_00417900(world, cell, -(DAT_004d7100[item->type].amount * damage),
                             item->x, item->y);
            }
        }
        item->field_04 -= (s16)damage;
        if (item->field_04 <= 0) {
            item->type = 0xffff;
            item->field_08 = 0;
        }
    }
}
