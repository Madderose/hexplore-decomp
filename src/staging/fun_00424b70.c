#include "hexplore_types.h"

typedef struct Fun00424b70Map Fun00424b70Map;
typedef struct Fun00424b70Object Fun00424b70Object;
typedef struct Fun00424b70Item Fun00424b70Item;
typedef struct Fun00424b70Door Fun00424b70Door;
typedef struct Fun00424b70Switch Fun00424b70Switch;
typedef struct Fun00424b70Slot Fun00424b70Slot;
typedef struct Fun00424b70Place Fun00424b70Place;
typedef struct Fun00424b70Entry Fun00424b70Entry;
typedef struct Fun00424b70Hero Fun00424b70Hero;

struct Fun00424b70Object {
    u8 unknown_00[0x74];
    Fun00424b70Map *map;
    u8 unknown_78[0xec];
};

struct Fun00424b70Item {
    u8 unknown_00[0x14];
};

struct Fun00424b70Door {
    u8 unknown_00[0x88];
};

struct Fun00424b70Switch {
    u8 unknown_00[0x60];
};

struct Fun00424b70Map {
    u8 unknown_00[0x10];
    s32 number;
    u8 unknown_14[0x10];
    u8 *layer;
    u8 unknown_28[0x10];
    Fun00424b70Item *items;
    s32 item_count;
    u8 unknown_40[0x10];
    Fun00424b70Door *doors;
    s32 door_count;
    u8 unknown_58[0x0c];
    Fun00424b70Switch *switches;
    s32 switch_count;
    Fun00424b70Object *objects;
    s32 object_count;
    u8 unknown_74[0x10];
    u16 *grid;
    s32 width;
    s32 height;
    u8 unknown_90[0x30];
    s32 field_c0;
    u8 unknown_c4[0x2c];
    u8 *table;
    u8 unknown_f4[0x14];
};

struct Fun00424b70Slot {
    s32 active;
    u8 unknown_04[0x04];
    s32 source_map;
    u8 unknown_0c[0x08];
    s32 target_map;
    u8 unknown_18[0x1c];
};

struct Fun00424b70Place {
    u8 unknown_00[0x10];
};

struct Fun00424b70Entry {
    u8 unknown_00[0x0c];
};

struct Fun00424b70Hero {
    u32 active;
    s32 id;
    u8 unknown_008[0x1c8];
    s32 sound_bank;
    u8 unknown_1d4[0x08];
    s32 map;
    s32 field_1e0;
    s32 field_1e4;
    u8 unknown_1e8[0x38];
    s32 field_220;
    u8 unknown_224[0x40];
    u32 state_flags;
    u8 unknown_268[0x70];
    Fun00424b70Place places[8];
    s32 place;
    Fun00424b70Entry entries[8];
    s32 entry;
    u8 unknown_3c0[0x10];
};

extern char DAT_004e5fe0[];
extern s32 DAT_00453bb0;
extern s32 DAT_00453bb4;
extern s32 DAT_004e5f50;
extern s32 DAT_004e5f60;
extern s32 DAT_004e5f64;
extern s32 DAT_004e5f68;
extern s32 DAT_004e5fe4;
extern s32 DAT_004e609c;
extern s32 DAT_004e5db8;
extern s32 DAT_004e5dbc;
extern s32 DAT_004e5dc0;
extern s32 DAT_004e5dc4;
extern s32 DAT_00574a20;
extern s32 DAT_004ddf08;
extern u8 DAT_004eb750[];
extern s32 DAT_004eb780;
extern Fun00424b70Hero DAT_0044e400[];
extern Fun00424b70Map DAT_004dbd00[];
extern Fun00424b70Slot DAT_00446050[0x78];

extern s32 FUN_00406e40(const char *path, s32 mode);
extern s32 FUN_00406fc0(s32 file, void *buffer, s32 size);
extern s32 FUN_00407000(s32 file);
extern void FUN_00412bf0(s32 show_text);
extern void FUN_00425360(void);
extern void FUN_00417e40(Fun00424b70Hero *hero);
extern void FUN_004129a0(void);
extern void FUN_00424270(s32 *location, s32 episode, s32 level, s32 mode);
extern void FUN_00415900(void *ptr);
extern void *FUN_004157d0(s32 size, u16 flags);
extern void FUN_00417ee0(s32 *unused, s32 hero_id, s32 slot_index);
extern u32 FUN_00416b40(void);
extern void FUN_00416b20(void);
extern void FUN_00416d90(s32 first_value, s32 second_value);
extern s32 FUN_00419900(s32 expected_id, u32 flag_mask, s32 expected_key);
extern void FUN_004169f0(s32 error_code);
extern void FUN_00429890(s32 index);
extern void FUN_004094f0(Fun00424b70Hero *hero, s32 mode);
extern s32 FUN_00416d70(void);
extern void FUN_00406c80(u8 *target);

static __inline void LinkObjects(Fun00424b70Map *owner)
{
    Fun00424b70Object *current = owner->objects;
    s32 n;

    for (n = 0; n < owner->object_count; current++, n++) {
        current->map = owner;
    }
}

// @hexplore 0x00424b70
// src: EXE 0x00424b70
void FUN_00424b70(const char *path)
{
    char name[0x14] = {0};
    s32 file;
    s32 i;
    s32 value;
    s32 level;
    s32 episode;
    s32 first;
    s32 second;
    s32 unused;
    Fun00424b70Hero *saved;
    Fun00424b70Hero *source;

    file = FUN_00406e40(path, 1);
    FUN_00406fc0(file, &i, 4);
    if (i != 0xf) {
        FUN_00407000(file);
        return;
    }
    FUN_00406fc0(file, name, sizeof(name));
    FUN_00406fc0(file, &episode, 4);
    FUN_00406fc0(file, &level, 4);
    FUN_00406fc0(file, &unused, 4);
    FUN_00406fc0(file, DAT_004e5fe0, 4);
    FUN_00406fc0(file, &DAT_004e609c, 4);
    FUN_00406fc0(file, &DAT_00453bb0, 4);
    FUN_00406fc0(file, &DAT_004e5f60, 4);
    FUN_00406fc0(file, &DAT_004e5f68, 4);
    FUN_00406fc0(file, &DAT_004e5f64, 4);
    DAT_00574a20 = 0;
    FUN_00412bf0(1);
    FUN_00425360();
    for (i = 0; i < 4; i++) {
        FUN_00417e40(&DAT_0044e400[i]);
    }
    FUN_004129a0();
    FUN_00424270(&DAT_004eb780, episode, level, -1);
    FUN_00406fc0(file, &first, 4);
    FUN_00406fc0(file, &second, 4);
    FUN_00406fc0(file, &value, 4);
    DAT_004e5db8 = value;
    FUN_00406fc0(file, &value, 4);
    DAT_004e5dbc = value;
    FUN_00406fc0(file, &value, 4);
    DAT_004e5dc0 = value;
    FUN_00406fc0(file, &value, 4);
    DAT_004e5dc4 = value;
    FUN_00406fc0(file, &value, 4);
    DAT_004e5f50 = value;

    for (i = 0; i < DAT_004ddf08; i++) {
        Fun00424b70Map *map = &DAT_004dbd00[i];
        s32 size = map->height * map->width;

        FUN_00406fc0(file, map->grid, size * 2);
        FUN_00406fc0(file, map->layer, size);
        FUN_00406fc0(file, map->doors, map->door_count * sizeof(Fun00424b70Door));
        FUN_00406fc0(file, map->switches, map->switch_count * sizeof(Fun00424b70Switch));
        FUN_00406fc0(file, map->objects, map->object_count * sizeof(Fun00424b70Object));
        FUN_00406fc0(file, &value, 4);
        map->item_count = value;
        FUN_00415900(map->items);
        map->items = (Fun00424b70Item *)FUN_004157d0(map->item_count * sizeof(Fun00424b70Item),
                                                     0x8013);
        FUN_00406fc0(file, map->items, map->item_count * sizeof(Fun00424b70Item));
        FUN_00406fc0(file, map->table, 0x258);
        FUN_00406fc0(file, &value, 4);
        map->field_c0 = value;
    }

    FUN_00406fc0(file, DAT_00446050, sizeof(DAT_00446050));
    {
        Fun00424b70Slot *slot = DAT_00446050;
        s32 n;

        for (n = 0; n < 0x78; n++, slot++) {
            if (slot->active != 0) {
                slot->source_map = (s32)&DAT_004dbd00[slot->source_map];
                slot->target_map = (s32)&DAT_004dbd00[slot->target_map];
            }
        }
    }

    saved = (Fun00424b70Hero *)FUN_004157d0(19 * sizeof(Fun00424b70Hero), 0x8001);
    FUN_00406fc0(file, saved, 19 * sizeof(Fun00424b70Hero));
    FUN_00407000(file);

    source = saved;
    for (i = 0; i < 19; source++, i++) {
        DAT_0044e400[i].active = 0;
        if (source->active != 0) {
            s32 field_220;
            s32 sound_bank;
            s32 field_1e4;
            s32 field_1e0;

            FUN_00417ee0(&DAT_004eb780, source->id, i);
            field_1e0 = DAT_0044e400[i].field_1e0;
            field_220 = DAT_0044e400[i].field_220;
            sound_bank = DAT_0044e400[i].sound_bank;
            field_1e4 = DAT_0044e400[i].field_1e4;
            DAT_0044e400[i] = *source;
            DAT_0044e400[i].field_1e0 = field_1e0;
            DAT_0044e400[i].field_220 = field_220;
            DAT_0044e400[i].sound_bank = sound_bank;
            DAT_0044e400[i].field_1e4 = field_1e4;
            DAT_0044e400[i].map = (s32)&DAT_004dbd00[DAT_0044e400[i].map];
            if (DAT_0044e400[i].entry == -1) {
                DAT_0044e400[i].entry = 0;
            } else {
                DAT_0044e400[i].entry = (s32)&DAT_0044e400[i].entries[DAT_0044e400[i].entry];
            }
            if (DAT_0044e400[i].place == -1) {
                DAT_0044e400[i].place = 0;
            } else {
                DAT_0044e400[i].place = (s32)&DAT_0044e400[i].places[DAT_0044e400[i].place];
            }
        }
    }
    FUN_00415900(saved);

    for (i = 0; i < DAT_004ddf08; i++) {
        LinkObjects(&DAT_004dbd00[i]);
    }

    if (FUN_00416b40() == 0) {
        FUN_00416b20();
    }
    FUN_00416d90(first, second);
    value = FUN_00419900(0, 8, DAT_004e5fe4);
    if (value == -1) {
        FUN_004169f0(0x10);
    }
    FUN_00429890(((Fun00424b70Map *)DAT_0044e400[value].map)->number);
    DAT_0044e400[value].state_flags &= ~1;
    FUN_004094f0(&DAT_0044e400[value], 1);
    DAT_00453bb4 = FUN_00416d70();
    FUN_00406c80(DAT_004eb750);
}
