#include "hexplore_types.h"

extern "C" {

struct Fun00404440Actor {
    u8 reserved_00[0x14];
    s32 amount;
    u8 reserved_18[0x124];
    s32 x;
    s32 y;
    u8 reserved_144[0x20];
};

struct Fun00404440Cell {
    u8 reserved_00[0x0c];
    u32 flags;
    u8 reserved_10[0x78];
};

struct Fun00404440World {
    u8 reserved_00[0x50];
    struct Fun00404440Cell* cells;
    u8 reserved_54[0x18];
    struct Fun00404440Actor* actors;
    s32 actor_count;
};

extern void FUN_00409990(struct Fun00404440World* world, s32 x, s32 y, s32* kind, s32* cell_index);
extern void FUN_00417900(struct Fun00404440World* world, struct Fun00404440Cell* cell, s32 amount,
                         s32 x, s32 y);

// @hexplore 0x00404440
// src: EXE 0x00404440
void FUN_00404440(struct Fun00404440World* world)
{
    s32 i;
    struct Fun00404440Actor* actor;
    s32 kind;
    s32 cell_index;

    for (i = 0, actor = world->actors; i < world->actor_count; actor++, i++) {
        FUN_00409990(world, actor->x, actor->y, &kind, &cell_index);
        if (kind == 2 && actor->amount > 0) {
            struct Fun00404440Cell* cell = &world->cells[cell_index];

            if (!(cell->flags & 0x1000)) {
                FUN_00417900(world, cell, actor->amount, actor->x, actor->y);
            }
        }
    }
}

}
