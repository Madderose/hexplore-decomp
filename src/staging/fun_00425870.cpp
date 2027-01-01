#include "hexplore_types.h"

struct Fun00425870Tile {
    u8 reserved_00[0x0c];
    u16 id;
    u16 x;
    u16 y;
    u16 reserved_12;
};

struct Fun00425870Object {
    u8 reserved_00[0x14];
    s32 field_14;
    u8 reserved_18[0x20];
    struct Fun00425870Tile *tiles;
    s32 tile_count;
    u8 reserved_40[0x90];
    u8 state_d0[4];
};

extern "C" {
extern s32 DAT_004dbbec;
extern s32 DAT_004dbbf0;
extern s32 FUN_00416d50(void);
extern void FUN_00425900(u8 *state, struct Fun00425870Tile *tile, s32 x, s32 y, s32 value);
}

// @hexplore 0x00425870
// src: EXE 0x00425870
extern "C" void FUN_00425870(struct Fun00425870Object *object)
{
    s32 i;
    s32 now;
    struct Fun00425870Tile *tile;
    s32 x;
    s32 y;

    now = FUN_00416d50();
    if (DAT_004dbbf0 + 100 < now) {
        DAT_004dbbec = 1;
        DAT_004dbbf0 = now;
    } else {
        DAT_004dbbec = 0;
    }

    for (tile = object->tiles, i = 0; i < object->tile_count; tile++, i++) {
        if (tile->id != 0xffff) {
            x = (tile->x << 4) + 8;
            y = (tile->y << 4) + 8;
            FUN_00425900(object->state_d0, tile, x, y, object->field_14);
        }
    }
}
