#include "hexplore_types.h"

typedef struct Fun0040ec60Cell {
    s32 occupant;
    u8 reserved_04[0x04];
    s32 field_08;
    u32 flags;
    u8 reserved_10[0x4a];
    s16 field_5a;
    u8 reserved_5c[0x27];
    u8 field_83;
    u8 field_84;
    u8 reserved_85[0x03];
} Fun0040ec60Cell;

typedef struct Fun0040ec60Entry {
    s32 active;
    u8 reserved_04[0x18];
    s32 field_1c;
    u8 reserved_20[0x10];
    s32 field_30;
    s32 field_34;
    u8 reserved_38[0x28];
} Fun0040ec60Entry;

typedef struct Fun0040ec60Actor {
    u32 flags;
    u8 reserved_04[0x160];
} Fun0040ec60Actor;

typedef struct Fun0040ec60World {
    u8 reserved_00[0x50];
    Fun0040ec60Cell *cells;
    u8 reserved_54[0x10];
    Fun0040ec60Entry *entries;
    u8 reserved_68[0x04];
    Fun0040ec60Actor *actors;
} Fun0040ec60World;

typedef struct Fun0040ec60Event {
    u8 reserved_00[0x14];
    Fun0040ec60World *world;
    s32 kind;
    s32 index;
} Fun0040ec60Event;

extern void FUN_004239d0(Fun0040ec60World *world, u32 select_mask, s32 kind, u32 mask);
extern void FUN_00409990(Fun0040ec60World *world, s32 x, s32 y, s32 *kind, s32 *cell_index);
extern void FUN_00417900(Fun0040ec60World *world, Fun0040ec60Cell *cell, s32 value, s32 x, s32 y);
extern void FUN_00423950(Fun0040ec60World *world, s32 x, s32 y, u32 mask);
extern void FUN_00401b50(Fun0040ec60Actor *actor);

// @hexplore 0x0040ec60
// src: EXE 0x0040ec60
void FUN_0040ec60(Fun0040ec60Event *event)
{
    switch (event->kind) {
    case 4: {
        Fun0040ec60Cell *cell = &event->world->cells[event->index];

        FUN_004239d0(event->world, 2, cell->field_08, cell->field_84);
        FUN_004239d0(event->world, 2, cell->field_08, cell->field_83);
        cell->occupant = 0;
        break;
    }
    case 5: {
        Fun0040ec60Entry *entry = &event->world->entries[event->index];

        if (entry->active != 0) {
            s32 kind;
            s32 cell_index;

            FUN_00409990(event->world, entry->field_30, entry->field_34, &kind, &cell_index);
            if (kind == 2) {
                Fun0040ec60Cell *cell = &event->world->cells[cell_index];

                if (cell->occupant != 0 && !(cell->flags & 0x2000) && cell->field_5a != 0) {
                    FUN_00417900(event->world, cell, -entry->field_1c, -1, -1);
                }
            }
            FUN_00423950(event->world, entry->field_30, entry->field_34, 2);
            entry->active = 0;
        }
        break;
    }
    case 7: {
        Fun0040ec60Actor *actor = &event->world->actors[event->index];

        if (actor->flags & 1) {
            FUN_00401b50(actor);
        }
        break;
    }
    }
}
