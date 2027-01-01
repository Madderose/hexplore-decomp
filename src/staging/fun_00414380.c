#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hexplore_types.h"

typedef struct Fun00414380Entry {
    u8 reserved_00[0x10];
    s32 field_10;
    s32 field_14;
    u8 reserved_18[0xf0];
} Fun00414380Entry;

typedef struct Fun00414380Hero {
    u8 reserved_00[0x1dc];
    Fun00414380Entry *entry;
    u8 reserved_1e0[0x14];
    s32 pos_x;
    s32 pos_y;
    s32 field_1fc;
    s32 field_200;
    u8 reserved_204[0x14];
    s32 prev_x;
    s32 prev_y;
    u8 reserved_220[0x90];
    s32 tile_x;
    s32 tile_y;
    u8 reserved_2b8[0x118];
} Fun00414380Hero;

typedef struct Fun00414380Spawn {
    s32 x;
    s32 y;
    u8 reserved_08[0x0c];
} Fun00414380Spawn;

typedef struct Fun00414380Obj {
    u8 reserved_00[0xc0];
    s32 field_c0;
} Fun00414380Obj;

extern s32 DAT_00574a20;
extern Fun00414380Hero DAT_0044e400[];
extern s32 DAT_004eb780[];
extern Fun00414380Spawn DAT_004e5f04[];
extern s32 DAT_004ddf0c;
extern Fun00414380Entry DAT_004dbd00[];
extern s32 DAT_004e5fe4;
extern Fun00414380Obj *DAT_004dbcf4;

extern void FUN_00425360(void);
extern void FUN_004129a0(void);
extern void FUN_00412bf0(s32 flag);
extern void FUN_00417e40(Fun00414380Hero *hero);
extern void FUN_00424270(s32 *info, s32 arg0, s32 arg1, s32 arg2);
extern void FUN_00417ee0(s32 *info, s32 hero_id, s32 slot_index);
extern void FUN_00414c80(s32 flag, s32 a, s32 b);
extern void FUN_00419990(s32 a, s32 b, s32 c);
extern void FUN_00429890(s32 value);
extern void FUN_004094f0(Fun00414380Hero *hero, s32 flag);

// @hexplore 0x00414380
// src: EXE 0x00414380
void FUN_00414380(s32 arg0, s32 arg1)
{
    s32 i;
    s32 count;
    Fun00414380Hero *hero;

    DAT_00574a20 = 0;
    FUN_00425360();
    FUN_004129a0();
    DAT_00574a20 = 0;
    FUN_00412bf0(1);
    FUN_00425360();
    for (i = 0; i < 4; i++) {
        FUN_00417e40(&DAT_0044e400[i]);
    }
    FUN_00424270(DAT_004eb780, arg0, arg1, 0);
    count = (DAT_004eb780[1] + DAT_004eb780[2] + DAT_004eb780[0] != 0) ? 4 : 1;
    for (i = 0; i < count; i++) {
        FUN_00417ee0(DAT_004eb780, i, i);
        hero = &DAT_0044e400[i];
        hero->entry = &DAT_004dbd00[DAT_004ddf0c];
        hero->pos_x = DAT_004e5f04[i].x * 16 + 8;
        hero->pos_y = DAT_004e5f04[i].y * 16 + 8;
        hero->prev_x = hero->pos_x;
        hero->prev_y = hero->pos_y;
        hero->tile_x = hero->pos_x >> 4;
        hero->tile_y = hero->pos_y >> 4;
        hero->field_1fc = DAT_004dbd00[DAT_004ddf0c].field_14;
        hero->field_200 = 0;
    }
    FUN_00414c80(0, DAT_004eb780[0], DAT_004eb780[1]);
    FUN_00419990(0, 12, DAT_004e5fe4);
    FUN_00429890(DAT_0044e400[0].entry->field_10);
    FUN_004094f0(&DAT_0044e400[0], 1);
    DAT_004dbcf4->field_c0 = 0x300;
}
