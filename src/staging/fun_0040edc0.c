#include "hexplore_types.h"

typedef struct Fun0040edc0Cell {
    s32 occupant;
    u8 reserved_04[0x08];
    u32 flags;
    u8 reserved_10[0x4a];
    s16 field_5a;
    u8 reserved_5c[0x2c];
} Fun0040edc0Cell;

typedef struct Fun0040edc0Entry {
    s32 active;
    u8 reserved_04[0x18];
    s32 field_1c;
    u8 reserved_20[0x10];
    s32 field_30;
    s32 field_34;
    u8 reserved_38[0x28];
} Fun0040edc0Entry;

typedef struct Fun0040edc0Actor {
    u8 reserved_00[0x164];
} Fun0040edc0Actor;

typedef struct Fun0040edc0World {
    u8 reserved_00[0x50];
    Fun0040edc0Cell *cells;
    u8 reserved_54[0x10];
    Fun0040edc0Entry *entries;
    u8 reserved_68[0x04];
    Fun0040edc0Actor *actors;
} Fun0040edc0World;

typedef struct Fun0040edc0Event {
    u8 reserved_00[0x14];
    Fun0040edc0World *world;
    s32 kind;
    s32 index;
} Fun0040edc0Event;

extern void FUN_00409990(Fun0040edc0World *world, s32 x, s32 y, s32 *kind, s32 *cell_index);
extern void FUN_00417900(Fun0040edc0World *world, Fun0040edc0Cell *cell, s32 value, s32 x, s32 y);
extern void FUN_00423910(Fun0040edc0World *world, s32 x, s32 y, s32 value);
extern void FUN_00401760(Fun0040edc0World *world, Fun0040edc0Actor *actor);

// @hexplore 0x0040edc0
// src: EXE 0x0040edc0
void FUN_0040edc0(Fun0040edc0Event *event)
{
    switch (event->kind) {
    case 5: {
        Fun0040edc0Entry *entry = &event->world->entries[event->index];
        if (entry->active == 0) {
            s32 kind;
            s32 cell_index;

            FUN_00409990(event->world, entry->field_30, entry->field_34, &kind, &cell_index);
            if (kind == 2) {
                Fun0040edc0Cell *cell = &event->world->cells[cell_index];
                if (cell->occupant != 0 && !(cell->flags & 0x2000) && cell->field_5a != 0) {
                    FUN_00417900(event->world, cell, entry->field_1c, entry->field_30, entry->field_34);
                }
            }
            FUN_00423910(event->world, entry->field_30, entry->field_34, 2);
            entry->active = 1;
        }
        break;
    }
    case 7:
        FUN_00401760(event->world, &event->world->actors[event->index]);
        break;
    }
}
