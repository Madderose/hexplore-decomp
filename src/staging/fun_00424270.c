#include "hexplore_types.h"

typedef struct Fun00424270Unit {
    u32 flags;
    u8 reserved_004[0x70];
    struct Fun00424270Map *map;
    u8 reserved_078[0xc4];
    s32 x;
    s32 y;
    u8 reserved_144[0x20];
} Fun00424270Unit;

typedef struct Fun00424270Record48 {
    u8 reserved_00[0x14];
} Fun00424270Record48;

typedef struct Fun00424270Kind {
    u8 reserved_00[0x88];
} Fun00424270Kind;

typedef struct Fun00424270Record5c {
    u8 reserved_00[0x10];
} Fun00424270Record5c;

typedef struct Fun00424270Record64 {
    u8 reserved_00[0x60];
} Fun00424270Record64;

typedef struct Fun00424270Map {
    u8 reserved_000[0x14];
    s32 value_14;
    u8 *block_18;
    u8 *tile_types;
    u8 *tile_kinds;
    u8 *layer_24;
    u8 *layer_28;
    u8 reserved_02c[0x08];
    u8 *block_34;
    u8 *block_38;
    u8 reserved_03c[0x0c];
    Fun00424270Record48 *records_48;
    s32 record_48_count;
    Fun00424270Kind *kinds;
    s32 kind_count;
    u8 reserved_058[0x04];
    Fun00424270Record5c *records_5c;
    s32 record_5c_count;
    Fun00424270Record64 *records_64;
    s32 record_64_count;
    Fun00424270Unit *units;
    s32 unit_count;
    u8 reserved_074[0x10];
    u16 *cells_84;
    s32 width;
    s32 height;
    u8 reserved_090[0x60];
    u8 *block_f0;
    u8 reserved_0f4[0x14];
} Fun00424270Map;

typedef struct Fun00424270Hero {
    u8 reserved_000[0x1dc];
    Fun00424270Map *map;
    u8 reserved_1e0[0x14];
    s32 x;
    s32 y;
    s32 value_1fc;
    s32 angle;
    u8 reserved_204[0x14];
    s32 previous_x;
    s32 previous_y;
    u8 reserved_220[0x90];
    s32 target_x;
    s32 target_y;
    u8 reserved_2b8[0x118];
} Fun00424270Hero;

typedef struct Fun00424270Spawn {
    s32 hero_id;
    s32 map_index;
    s32 x;
    s32 y;
    s32 angle;
} Fun00424270Spawn;

typedef struct Fun00424270Location {
    s32 episode;
    s32 level;
    s32 value;
} Fun00424270Location;

extern Fun00424270Map DAT_004dbd00[];
extern s32 DAT_004ddf08;
extern s32 DAT_004ddf0c;
extern s32 *DAT_004ddf10;
extern s32 DAT_004ddf14;
extern u8 *DAT_004d70b0;
extern s32 DAT_004400e0;
extern s32 DAT_004e5da8;
extern s32 DAT_004e5dac;
extern s32 DAT_004e5db0;
extern s32 DAT_004e5db4;
extern s32 DAT_004e5dc8;
// @sym _DAT_004e5dd0 0x004e5dd0
extern Fun00424270Spawn DAT_004e5dd0[];
extern s32 DAT_004e5f64;
extern s32 DAT_004e5f74;
extern s32 DAT_004e5fb8;
extern s32 DAT_004ecaa0;
// @sym _DAT_0044e400 0x0044e400
extern Fun00424270Hero DAT_0044e400[];

extern s32 FUN_0042b370(char *dst, const char *fmt, ...);
extern void FUN_00417090(char *path);
extern s32 FUN_00406e40(char *path, s32 mode);
extern void FUN_00406fc0(s32 handle, void *buffer, s32 size);
extern void FUN_00407000(s32 handle);
extern u8 *FUN_004157d0(s32 size, s32 flags);
extern s32 FUN_00421cd0(u8 *data, s32 size, s32 tag);
extern s32 FUN_0042a9e0(u8 *data, s32 size);
extern void FUN_00423910(Fun00424270Map *map, s32 x, s32 y, s32 flags);
extern void FUN_00401dd0(Fun00424270Unit *unit);
extern void FUN_004237c0(Fun00424270Map *map);
extern void FUN_00417160(Fun00424270Map *map, s32 value);
extern void FUN_004117d0(Fun00424270Map *map, s32 value);
extern void FUN_00411bc0(Fun00424270Map *map);
extern void FUN_00425f60(Fun00424270Map *map);
extern void FUN_00404440(Fun00424270Map *map);
extern void FUN_00417ee0(Fun00424270Location *location, s32 hero_id, s32 slot_index);
extern void FUN_0040a9e0(void);
extern void FUN_00420d40(s32 value);
extern void FUN_004168d0(s32 *value);

static __inline void start_level(Fun00424270Location *location)
{
    Fun00424270Hero *hero;
    s32 i;

    for (i = 0; i < DAT_004ddf08; i++) {
        FUN_004237c0(&DAT_004dbd00[i]);
        FUN_00417160(&DAT_004dbd00[i], 0);
        FUN_004117d0(&DAT_004dbd00[i], 0);
        FUN_00411bc0(&DAT_004dbd00[i]);
        FUN_00425f60(&DAT_004dbd00[i]);
        FUN_00404440(&DAT_004dbd00[i]);
    }
    for (i = 0; i < DAT_004e5dc8; i++) {
        FUN_00417ee0(location, DAT_004e5dd0[i].hero_id, i + 4);
        hero = &DAT_0044e400[i + 4];
        hero->map = &DAT_004dbd00[DAT_004e5dd0[i].map_index];
        hero->x = DAT_004e5dd0[i].x * 16 + 8;
        hero->y = DAT_004e5dd0[i].y * 16 + 8;
        hero->previous_x = hero->x;
        hero->previous_y = hero->y;
        hero->target_x = hero->x >> 4;
        hero->target_y = hero->y >> 4;
        hero->value_1fc = DAT_004dbd00[DAT_004e5dd0[i].map_index].value_14;
        hero->angle = DAT_004e5dd0[i].angle & 0x7ff;
    }
}

// @hexplore 0x00424270
// src: EXE 0x00424270
void level_load_episode_data(Fun00424270Location *location, s32 episode, s32 level, s32 mode)
{
    char path[256];
    s32 file_handle;
    s32 file_size;
    s32 delta;
    s32 table_offset;
    s32 block_size;
    s32 unit_index;
    s32 area;
    s32 aligned_area;
    u8 *position;
    Fun00424270Unit *unit;
    s32 i;
    s32 map_index;

    FUN_0042b370(path, "%s%d\\%s%02d\\E%dL%02d.BIN", "EPISODE", episode, "LEVEL", level,
                 episode, level);
    FUN_00417090(path);
    file_handle = FUN_00406e40(path, 1);
    FUN_00406fc0(file_handle, &file_size, 4);
    FUN_00406fc0(file_handle, DAT_004dbd00, 0xa258);
    location->episode = episode;
    location->level = level;
    location->value = DAT_004ddf0c;
    DAT_004d70b0 = FUN_004157d0(file_size - 0xa258, 0x8011);
    FUN_00406fc0(file_handle, DAT_004d70b0, file_size - 0xa258);

    delta = (s32)DAT_004d70b0 - 0xa258;
    table_offset = (s32)DAT_004ddf10;
    DAT_004ddf10 = (s32 *)DAT_004d70b0;
    for (i = 0; i < DAT_004ddf14; i++) {
        DAT_004ddf10[i] += delta;
    }
    position = (u8 *)(delta + table_offset);

    block_size = DAT_004e5dac;
    DAT_004e5dac = -1;
    DAT_004e5dac = FUN_00421cd0(position, block_size, DAT_004400e0);
    position += block_size;
    block_size = DAT_004e5db0;
    DAT_004e5db0 = -1;
    DAT_004e5db0 = FUN_00421cd0(position, block_size, DAT_004400e0);
    position += block_size;
    block_size = DAT_004e5da8;
    DAT_004e5da8 = -1;
    DAT_004e5da8 = FUN_0042a9e0(position, block_size);
    position += block_size;
    block_size = DAT_004e5db4;
    DAT_004e5db4 = -1;
    DAT_004e5db4 = FUN_00421cd0(position, block_size, DAT_004400e0);
    position += block_size;

    for (map_index = 0; map_index < DAT_004ddf08; map_index++) {
        block_size = (s32)DAT_004dbd00[map_index].block_18;
        DAT_004dbd00[map_index].block_18 = position;
        position += block_size;
        area = DAT_004dbd00[map_index].height * DAT_004dbd00[map_index].width;
        DAT_004dbd00[map_index].tile_types = position;
        aligned_area = (area + 3) & ~3;
        position += aligned_area;
        DAT_004dbd00[map_index].tile_kinds = position;
        position += aligned_area;
        DAT_004dbd00[map_index].layer_24 = position;
        position += aligned_area;
        DAT_004dbd00[map_index].layer_28 = position;
        position += aligned_area;
        DAT_004dbd00[map_index].block_34 = position;
        position += 0x1fa4;
        DAT_004dbd00[map_index].cells_84 = (u16 *)position;
        position += area * 2;
        DAT_004dbd00[map_index].block_f0 = position;
        DAT_004dbd00[map_index].units = (Fun00424270Unit *)(position + 0x258);
        unit = DAT_004dbd00[map_index].units;
        position = (u8 *)(unit + DAT_004dbd00[map_index].unit_count);
        for (unit_index = 0; unit_index < DAT_004dbd00[map_index].unit_count; unit++, unit_index++) {
            unit->map = &DAT_004dbd00[map_index];
            if (unit->flags != 0) {
                FUN_00423910(&DAT_004dbd00[map_index], unit->x, unit->y, 0x80);
                FUN_00401dd0(unit);
            }
        }
        DAT_004dbd00[map_index].records_48 = (Fun00424270Record48 *)position;
        position += DAT_004dbd00[map_index].record_48_count * sizeof(Fun00424270Record48);
        DAT_004dbd00[map_index].kinds = (Fun00424270Kind *)position;
        position += DAT_004dbd00[map_index].kind_count * sizeof(Fun00424270Kind);
        DAT_004dbd00[map_index].records_5c = (Fun00424270Record5c *)position;
        position += DAT_004dbd00[map_index].record_5c_count * sizeof(Fun00424270Record5c);
        DAT_004dbd00[map_index].records_64 = (Fun00424270Record64 *)position;
        position += DAT_004dbd00[map_index].record_64_count * sizeof(Fun00424270Record64);
    }

    for (i = 0; i < DAT_004ddf08; i++) {
        DAT_004dbd00[i].block_38 = FUN_004157d0(0x3e8, 0x8013);
        FUN_00406fc0(file_handle, DAT_004dbd00[i].block_38, 0x3e8);
    }
    FUN_00407000(file_handle);

    if (mode != -1) {
        start_level(location);
    }

    DAT_004e5f74 = 0;
    FUN_0040a9e0();
    FUN_00420d40(DAT_004e5f64);
    FUN_004168d0(&DAT_004ecaa0);
    DAT_004e5fb8 = 0;
}
