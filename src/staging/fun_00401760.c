#include "hexplore_types.h"

typedef struct Fun00401760Entry {
    u8 reserved_00[0x0c];
    u32 flags_0c;
    u8 reserved_10[0x78];
} Fun00401760Entry;

typedef struct Fun00401760Source {
    u8 reserved_00[0x14];
    s32 field_14;
    u8 reserved_18[0x38];
    Fun00401760Entry *entries;
} Fun00401760Source;

typedef struct Fun00401760Node {
    u8 reserved_00[0x04];
    s32 field_04;
    Fun00401760Source *source_08;
    s32 field_0c;
    s32 field_10;
    Fun00401760Source *source_14;
    s32 field_18;
    s32 field_1c;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2c;
} Fun00401760Node;

typedef struct Fun00401760Object {
    u32 flags_00;
    u32 flags_04;
    s32 field_08;
    u8 reserved_0c[0x08];
    s32 field_14;
    s32 tile_x;
    s32 tile_y;
    s32 field_20;
    s32 field_24;
    u8 reserved_28[0x1c];
    s32 field_44;
    s32 field_48;
    s32 field_4c;
    s32 field_50;
    s32 field_54;
    s32 field_58;
    u8 reserved_5c[0x04];
    s32 field_60;
    u8 reserved_64[0x10];
    Fun00401760Source *source;
    u8 reserved_78[0x04];
    s32 field_7c;
    s32 field_80;
    s32 field_84;
    s32 pos_x;
    s32 pos_y;
    s32 field_90;
    s32 field_94;
    s32 field_98;
    s32 field_9c;
    s32 field_a0;
    s32 field_a4;
    s32 field_a8;
    s32 prev_x;
    s32 prev_y;
    u8 reserved_b4[0x84];
    u8 field_138;
    u8 field_139;
    u8 reserved_13a[0x02];
    s32 field_13c;
    s32 field_140;
    u8 reserved_144[0x1e];
    u8 field_162;
    u8 field_163;
} Fun00401760Object;

extern s32 FUN_0041e120(Fun00401760Source *src, s32 x, s32 y);
extern s32 FUN_00416d70(void);
extern s32 FUN_00416d50(void);
extern void FUN_00423910(Fun00401760Source *src, s32 x, s32 y, s32 flags);
extern void FUN_00401dd0(Fun00401760Object *obj);
extern Fun00401760Node *FUN_0040e9b0(void);
extern void FUN_00409990(Fun00401760Source *src, s32 x, s32 y, s32 *out_a, s32 *out_b);
extern void FUN_00417900(Fun00401760Source *src, Fun00401760Entry *entry, s32 a, s32 x, s32 y);

// @hexplore 0x00401760
// src: EXE 0x00401760
void FUN_00401760(Fun00401760Source *src, Fun00401760Object *obj)
{
    s32 out_b;
    s32 out_a;
    Fun00401760Node *node;

    if (obj->flags_00 & 1) {
        return;
    }
    if (FUN_0041e120(src, obj->tile_x, obj->tile_y) == 1) {
        return;
    }
    obj->field_50 = obj->field_24;
    obj->field_4c = obj->field_48;
    obj->field_44 = 0;
    obj->field_54 = 3;
    obj->field_58 = FUN_00416d70();
    obj->flags_00 = 3;
    obj->source = src;
    obj->field_7c = 1;
    obj->field_80 = 0;
    obj->field_84 = 1;
    obj->pos_x = obj->tile_x * 16 + 8;
    obj->pos_y = obj->tile_y * 16 + 8;
    obj->prev_x = obj->pos_x;
    obj->prev_y = obj->pos_y;
    obj->field_90 = src->field_14;
    obj->field_94 = obj->field_20;
    obj->field_98 = 0;
    obj->field_9c = 0;
    obj->field_a0 = 0;
    obj->field_a4 = 0;
    obj->field_a8 = FUN_00416d50();
    obj->field_138 = 0xff;
    obj->field_139 = 0xff;
    obj->field_13c = obj->tile_x;
    obj->field_140 = obj->tile_y;
    obj->field_162 = 0;
    obj->field_163 = 0;
    obj->field_60 = -1;
    FUN_00423910(src, obj->tile_x, obj->tile_y, 0x80);
    FUN_00401dd0(obj);
    if (!(obj->flags_04 & 0x4000)) {
        node = FUN_0040e9b0();
        node->source_08 = src;
        node->source_14 = src;
        node->field_04 = 6;
        node->field_0c = 7;
        node->field_10 = obj->field_08;
        node->field_18 = 0;
        node->field_1c = 0;
        node->field_20 = 1;
        node->field_24 = 1;
        node->field_28 = obj->field_13c;
        node->field_2c = obj->field_140;
    }
    FUN_00409990(src, obj->field_13c, obj->field_140, &out_a, &out_b);
    if (out_a == 2 && obj->field_14 > 0) {
        if (!(src->entries[out_b].flags_0c & 0x1000)) {
            FUN_00417900(src, &src->entries[out_b], obj->field_14, obj->field_13c, obj->field_140);
        }
    }
}
