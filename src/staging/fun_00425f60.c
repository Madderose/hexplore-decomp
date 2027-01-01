#include "hexplore_types.h"

struct Fun00425f60Item {
    u8 reserved_00[0x04];
    s32 field_04;
    u8 reserved_08[0x04];
    u16 type;
    u16 x;
    u16 y;
    u8 reserved_12[0x02];
};

struct Fun00425f60Cell {
    s32 field_00;
    u8 reserved_04[0x08];
    u32 flags;
    u8 reserved_10[0x4a];
    u16 field_5a;
    u8 reserved_5c[0x2c];
};

struct Fun00425f60World {
    u8 reserved_00[0x38];
    struct Fun00425f60Item *items;
    s32 item_count;
    u8 reserved_40[0x10];
    struct Fun00425f60Cell *cells;
};

struct Fun00425f60Type {
    s32 amount;
    u8 reserved_04[0x38];
};

extern struct Fun00425f60Type DAT_004d7100[];
extern void FUN_00409990(struct Fun00425f60World *world, s32 x, s32 y, s32 *kind, s32 *cell_index);
extern void FUN_00417900(struct Fun00425f60World *world, struct Fun00425f60Cell *cell, s32 amount,
                         s32 x, s32 y);

// @hexplore 0x00425f60
// src: EXE 0x00425f60
void FUN_00425f60(struct Fun00425f60World *world)
{
    s32 i;
    struct Fun00425f60Item *item;
    s32 kind;
    s32 cell_index;

    for (i = 0, item = world->items; i < world->item_count; item++, i++) {
        if (item->type != 0xffff) {
            FUN_00409990(world, item->x, item->y, &kind, &cell_index);
            if (kind == 2) {
                struct Fun00425f60Cell *cell = &world->cells[cell_index];

                if (cell->field_00 && !(cell->flags & 0x4000) && cell->field_5a) {
                    FUN_00417900(world, cell, DAT_004d7100[item->type].amount * item->field_04, -1, -1);
                }
            }
        }
    }
}
