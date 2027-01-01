#include "hexplore_types.h"

struct Fun00418050Tile {
    u32 flags;
    u8 reserved_004[0x4c];
    s16 field_50;
    u8 reserved_052[0x36];
};

struct Fun00418050Map {
    u8 reserved_000[0x50];
    struct Fun00418050Tile *tiles;
    u8 reserved_054[0x7c];
    u8 field_d0[0x08];
    s32 field_d8;
};

struct Fun00418050Slot {
    void *map;
    u8 reserved_004[0x10];
    s16 field_14;
    s16 field_16;
    s16 field_18;
    u8 reserved_01a[0x0e];
};

struct Fun00418050Group {
    struct Fun00418050Slot slot_a;
    struct Fun00418050Slot slot_b;
    struct Fun00418050Slot slot_c;
};

struct Fun00418050Unit {
    u32 flags;
    u8 reserved_004[0x04];
    s32 index;
    u8 reserved_00c[0x04];
    s32 field_10;
    u8 reserved_014[0x1bc];
    s32 field_1d0;
    s32 field_1d4;
    s32 field_1d8;
    struct Fun00418050Map *map;
    u8 reserved_1e0[0x14];
    s32 field_1f4;
    s32 field_1f8;
    s32 field_1fc;
    u8 reserved_200[0xb0];
    s32 x;
    s32 y;
    u8 reserved_2b8[0x118];
};

HEXPLORE_STATIC_ASSERT(sizeof(struct Fun00418050Tile) == 0x88, tile_is_0x88);
HEXPLORE_STATIC_ASSERT(sizeof(struct Fun00418050Slot) == 0x28, slot_is_0x28);
HEXPLORE_STATIC_ASSERT(sizeof(struct Fun00418050Group) == 0x78, group_is_0x78);
HEXPLORE_STATIC_ASSERT(sizeof(struct Fun00418050Unit) == 0x3d0, unit_is_0x3d0);

extern struct Fun00418050Unit DAT_0044e400[4];
extern struct Fun00418050Unit DAT_0044f340[15];
extern struct Fun00418050Group DAT_0044e220[];
extern s32 DAT_004e6098;
extern s32 DAT_0044e21c;
extern s32 DAT_004e5fe4;
extern s32 DAT_0044b118;

extern void FUN_00423950(struct Fun00418050Map *map, s32 x, s32 y, s32 mask);
extern void FUN_00409990(struct Fun00418050Map *map, s32 x, s32 y, s32 *out_type, s32 *out_index);
extern u32 FUN_00423990(struct Fun00418050Map *map, s32 x, s32 y);
extern s32 FUN_0041bf10(struct Fun00418050Unit *unit, s32 arg1, s32 arg2, s32 arg3);
extern void FUN_00418640(struct Fun00418050Unit *unit);
extern void FUN_00418a90(struct Fun00418050Map *map, struct Fun00418050Unit *unit, s32 flags);
extern void FUN_00411050(u8 *arg0, struct Fun00418050Slot *slot, s32 flag);
extern s32 FUN_00407140(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern void FUN_00423910(struct Fun00418050Map *map, s32 x, s32 y, s32 mask);
extern void FUN_0040a8d0(struct Fun00418050Map *map, s32 *handle, s32 x, s32 y);
extern void FUN_0040a680(struct Fun00418050Map *map, s32 arg1, s32 arg2, s32 *handle, s32 x, s32 y, s32 arg6);

// @hexplore 0x00418050
// src: EXE 0x00418050
void FUN_00418050(struct Fun00418050Map *map, s32 flags)
{
    s32 i;
    struct Fun00418050Unit *unit;
    s32 hit_type;
    s32 hit_index;
    struct Fun00418050Tile *tile;
    s32 draw_flag;

    for (i = 0, unit = DAT_0044e400; i < 4; i++, unit++) {
        if (unit->flags == 0) {
            continue;
        }
        if (unit->flags & 1) {
            if ((DAT_004e6098 & 2) || !DAT_004e6098) {
                FUN_00423950(unit->map, unit->x, unit->y, 0x80);
                if (!DAT_0044e21c && (flags & 2)) {
                    FUN_00409990(unit->map, unit->x, unit->y, &hit_type, &hit_index);
                    if (hit_type == 2) {
                        tile = &unit->map->tiles[hit_index];
                        if (tile->field_50 > 0) {
                            if (!(FUN_00423990(unit->map, unit->x, unit->y) & 0x20)) {
                                if (tile->flags & 2) {
                                    if (FUN_0041bf10(unit, 0, tile->field_50, 0xff)) {
                                        FUN_00418640(unit);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        FUN_00418a90(map, unit, flags);
        if (unit->map == map) {
            draw_flag = flags & 1;
            if (unit->flags & 0x20000) {
                DAT_0044e220[unit->index].slot_a.field_14 = (s16)unit->field_1f4;
                DAT_0044e220[unit->index].slot_a.field_16 = (s16)unit->field_1f8;
                DAT_0044e220[unit->index].slot_a.field_18 = (s16)unit->field_1fc;
                DAT_0044e220[unit->index].slot_a.map = map;
                FUN_00411050(unit->map->field_d0, &DAT_0044e220[unit->index].slot_a, draw_flag);
            }
            if (unit->flags & 0x80000) {
                DAT_0044e220[unit->index].slot_b.field_14 = (s16)unit->field_1f4;
                DAT_0044e220[unit->index].slot_b.field_16 = (s16)unit->field_1f8;
                DAT_0044e220[unit->index].slot_b.field_18 = (s16)unit->field_1fc;
                DAT_0044e220[unit->index].slot_b.map = map;
                FUN_00411050(unit->map->field_d0, &DAT_0044e220[unit->index].slot_b, draw_flag);
            }
            if (unit->flags & 0x40000) {
                DAT_0044e220[unit->index].slot_c.field_14 = (s16)unit->field_1f4;
                DAT_0044e220[unit->index].slot_c.field_16 = (s16)unit->field_1f8;
                DAT_0044e220[unit->index].slot_c.field_18 = (s16)unit->field_1fc;
                DAT_0044e220[unit->index].slot_c.map = map;
                FUN_00411050(unit->map->field_d0, &DAT_0044e220[unit->index].slot_c, draw_flag);
            }
        }
        if (map && (unit->flags & 4) && (flags & 1) && unit->field_10 == DAT_004e5fe4) {
            if (unit->flags & 8) {
                map->field_d8 = FUN_00407140(map->field_d0, DAT_0044b118, 0,
                    unit->field_1f4, unit->field_1f8, unit->field_1fc, 0);
            } else {
                map->field_d8 = FUN_00407140(map->field_d0, DAT_0044b118, 1,
                    unit->field_1f4, unit->field_1f8, unit->field_1fc, 0);
            }
        }
        if ((DAT_004e6098 & 2) || !DAT_004e6098) {
            FUN_00423910(unit->map, unit->x, unit->y, 0x80);
        }
        if (unit->field_1d4 != -1) {
            FUN_0040a8d0(unit->map, &unit->field_1d4, unit->x, unit->y);
            if (unit->field_1d8 != -1 && unit->field_1d4 == -1) {
                FUN_0040a680(unit->map, unit->field_1d0, unit->field_1d8, &unit->field_1d4, unit->x, unit->y, 0);
                unit->field_1d8 = -1;
            }
        }
    }

    for (i = 0, unit = DAT_0044f340; i < 15; i++, unit++) {
        if (unit->flags != 0) {
            FUN_00423950(unit->map, unit->x, unit->y, 0x80);
            FUN_00418a90(map, unit, flags);
            FUN_00423910(unit->map, unit->x, unit->y, 0x80);
        }
    }
}
