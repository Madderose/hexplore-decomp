#include "hexplore_types.h"

typedef struct Fun004177a0Entry {
    s16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
    s16 f08;
    s16 f0a;
    s16 f0c;
    s16 f0e;
    s16 f10;
} Fun004177a0Entry;

typedef struct Fun004177a0Data {
    u8 raw[0x108];
} Fun004177a0Data;

typedef struct Fun004177a0World {
    u8 pad_00[0x34];
    Fun004177a0Entry *entries;
} Fun004177a0World;

typedef struct Fun004177a0Obj {
    u32 flags_00;
    u32 flags_04;
    s32 id;
    u8 pad_0c[0x0c];
    u32 flags_18;
    s32 timestamp;
    u8 pad_20[0x08];
    u32 entry_count;
    s32 entry_start;
    u8 pad_30[0x08];
    s32 field_38;
    u8 field_3c[0x45];
    u8 field_81;
    u8 field_82;
    u8 field_83;
    u8 field_84;
} Fun004177a0Obj;

typedef struct Fun004177a0Node {
    s32 f00;
    s32 f04;
    Fun004177a0World *world;
    s32 f0c;
    s32 id;
    Fun004177a0Data *data;
    s32 f18;
    s32 f1c;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2c;
    s32 f30;
} Fun004177a0Node;

extern s32 DAT_004e5dbc;
extern s32 DAT_004e5f58;
extern s32 DAT_004e5dc4;
extern s32 DAT_004e5dac;
extern Fun004177a0Data DAT_004dbd00[];

extern s32 FUN_00416d70(void);
extern void FUN_004239d0(Fun004177a0World *world, s32 kind, s32 id, s32 value);
extern void FUN_00423a50(Fun004177a0World *world, s32 kind, s32 id, s32 value);
extern void FUN_0040a650(s32 arg0, s32 arg1);
extern void FUN_0040a680(Fun004177a0World *world, s32 arg1, s32 arg2, u8 *arg3, s32 arg4, s32 arg5, s32 arg6);
extern Fun004177a0Node *FUN_0040e9b0(void);

// @hexplore 0x004177a0
// src: EXE 0x004177a0
void FUN_004177a0(Fun004177a0World *world, Fun004177a0Obj *obj)
{
    Fun004177a0Entry *entry;
    u32 count;

    if (obj->flags_00 == 0) {
        return;
    }

    obj->flags_00 &= ~2;
    obj->flags_00 |= 5;
    obj->timestamp = FUN_00416d70();
    FUN_004239d0(world, 2, obj->id, obj->field_84);
    FUN_00423a50(world, 2, obj->id, obj->field_83);

    if ((obj->flags_04 & 0x20) && !(obj->flags_18 & 0x400)) {
        DAT_004e5dbc++;
        obj->flags_18 |= 0x400;
        FUN_0040a650(DAT_004e5f58, 0x1d);
    }

    if ((obj->flags_04 & 0x40) && !(obj->flags_18 & 0x800)) {
        DAT_004e5dc4++;
        obj->flags_18 |= 0x800;
    }

    if (obj->field_38 != -1) {
        FUN_0040a680(world, DAT_004e5dac, obj->field_38, obj->field_3c, obj->field_81, obj->field_82, 2);
    }

    count = obj->entry_count;
    entry = &world->entries[obj->entry_start];
    while (count != 0) {
        Fun004177a0Node *node = FUN_0040e9b0();
        node->f04 = entry->f00;
        node->world = world;
        node->f0c = 4;
        node->id = obj->id;
        node->data = &DAT_004dbd00[entry->f02];
        node->f18 = entry->f04;
        node->f1c = entry->f06;
        node->f20 = entry->f08;
        node->f24 = entry->f0a;
        node->f28 = entry->f0c;
        node->f2c = entry->f0e;
        node->f30 = entry->f10;
        entry++;
        count--;
    }
}
