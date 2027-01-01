#include "hexplore_types.h"

struct Fun00411390Cell {
    u8 reserved_00[0x81];
    u8 x;
    u8 y;
    u8 reserved_83[5];
};

struct Fun00411390Item {
    u8 reserved_00[0x0c];
    s32 x;
    s32 y;
    u8 reserved_14[0x4c];
};

struct Fun00411390Actor {
    u8 reserved_00[0x13c];
    s32 x;
    s32 y;
    u8 reserved_144[0x20];
};

struct Fun00411390World {
    u8 reserved_00[0x04];
    s32 mode;
    u8 reserved_08[0x48];
    struct Fun00411390Cell *cells;
    u8 reserved_54[0x10];
    struct Fun00411390Item *items;
    u8 reserved_68[0x04];
    struct Fun00411390Actor *actors;
};

struct Fun00411390Event {
    u8 reserved_00[0x14];
    struct Fun00411390World *world;
    s32 source_kind;
    s32 source_index;
    s32 value_20;
    s32 value_24;
    s32 x;
    s32 y;
};

extern void FUN_00410ff0(struct Fun00411390World *world, s32 a, s32 x, s32 y, s32 b);

// @hexplore 0x00411390
// src: EXE 0x00411390
void FUN_00411390(struct Fun00411390Event *event)
{
    struct Fun00411390World *world = event->world;
    s32 x;
    s32 y;

    if (world->mode == 1 || world->mode == 0) {
        return;
    }
    switch (event->source_kind) {
    case 0:
        x = event->x;
        y = event->y;
        break;
    case 4:
        x = world->cells[event->source_index].x;
        y = world->cells[event->source_index].y;
        break;
    case 5:
        x = world->items[event->source_index].x;
        y = world->items[event->source_index].y;
        break;
    case 7:
        x = world->actors[event->source_index].x;
        y = world->actors[event->source_index].y;
        break;
    default:
        return;
    }
    FUN_00410ff0(world, event->value_20, x * 16 + 8, y * 16 + 8, event->value_24);
}
