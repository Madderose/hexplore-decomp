#include "hexplore_types.h"

struct Fun00411bc0Cell {
    s32 occupant;
    u8 reserved_04[0x08];
    u32 flags;
    u8 reserved_10[0x4a];
    s16 field_5a;
    u8 reserved_5c[0x2c];
};

struct Fun00411bc0Entry {
    s32 active;
    u8 reserved_04[0x18];
    s32 field_1c;
    u8 reserved_20[0x10];
    s32 field_30;
    s32 field_34;
    u8 reserved_38[0x28];
};

struct Fun00411bc0World {
    u8 reserved_00[0x50];
    struct Fun00411bc0Cell* cells;
    u8 reserved_54[0x10];
    struct Fun00411bc0Entry* entries;
    s32 entry_count;
};

extern "C" {
extern void FUN_00409990(struct Fun00411bc0World* world, s32 x, s32 y, s32* kind, s32* index);
extern void FUN_00417900(struct Fun00411bc0World* world, struct Fun00411bc0Cell* cell, s32 value, s32 first, s32 second);
void FUN_00411bc0(struct Fun00411bc0World* world);
}

// @hexplore 0x00411bc0
// src: EXE 0x00411bc0
void FUN_00411bc0(struct Fun00411bc0World* world)
{
    s32 i;
    struct Fun00411bc0Entry* entry = world->entries;

    for (i = 0; i < world->entry_count; entry++, i++) {
        s32 kind;
        s32 index;

        if (entry->active != 0) {
            FUN_00409990(world, entry->field_30, entry->field_34, &kind, &index);
            if (kind == 2) {
                struct Fun00411bc0Cell* cell = &world->cells[index];
                if (cell->occupant != 0 && !(cell->flags & 0x2000) && cell->field_5a != 0) {
                    FUN_00417900(world, cell, entry->field_1c, -1, -1);
                }
            }
        }
    }
}
