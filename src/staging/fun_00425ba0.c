#include <string.h>
#include "hexplore_types.h"

typedef struct Fun00425ba0Kind {
    s32 id;
    u8 unk_04[0x08];
    u32 flags;
} Fun00425ba0Kind;

typedef struct Fun00425ba0Entry {
    s32 field_00;
    s32 count;
    s32 field_08;
    u16 id;
    u16 x;
    u16 y;
    u8 field_12;
    u8 timer;
} Fun00425ba0Entry;

typedef struct Fun00425ba0Point {
    s32 x;
    s32 y;
} Fun00425ba0Point;

extern Fun00425ba0Point DAT_004dbbf8[8];
extern s32 DAT_004dbc38[16];
extern s32 DAT_004dbc78;
extern s32 DAT_004dbc7c;
extern s32 DAT_004e5f58;

extern void FUN_0040a680(void *world, s32 sound, s32 a, s32 b, s32 x, s32 y, s32 c);
extern u8 FUN_00423990(void *world, s32 x, s32 y);
extern void FUN_00409990(void *world, s32 x, s32 y, s32 *kind, s32 *cell_index);
extern Fun00425ba0Entry *FUN_00425e10(void *world, s32 x, s32 y);
extern s32 FUN_00425e60(void *world, Fun00425ba0Kind *kind, s32 count, s32 value, s32 x, s32 y);

// @hexplore 0x00425ba0
// src: EXE 0x00425ba0
/* Drops an item near a position, cycling through the remembered drop spots. */
void FUN_00425ba0(void *world, s32 x, s32 y, Fun00425ba0Kind *item, s32 count, s32 value, s32 mode)
{
    s32 placed;
    s32 n;
    s32 i;
    Fun00425ba0Point pos;
    s32 kind;
    s32 cell_index;
    s32 target_x;
    s32 target_y;
    Fun00425ba0Entry *entry;
    Fun00425ba0Point *offset;

    if (mode == 1) {
        for (i = 0; i < 8; i++) {
            DAT_004dbc38[DAT_004dbc78 + i * 2] = x;
            DAT_004dbc38[DAT_004dbc78 + i * 2 + 1] = y;
        }
        DAT_004dbc78 = 0;
        DAT_004dbc7c = 0;
        return;
    }
    if (mode == 2) {
        DAT_004dbc78 = 0;
        memset(DAT_004dbc38, 0, sizeof(DAT_004dbc38));
        if (DAT_004dbc7c == 1) {
            FUN_0040a680(world, DAT_004e5f58, 2, 0, x, y, 0);
        }
        DAT_004dbc7c = 0;
        return;
    }

    placed = 0;
    for (i = 0; i < 8; i++) {
        pos.x = DAT_004dbc38[DAT_004dbc78];
        pos.y = DAT_004dbc38[DAT_004dbc78 + 1];
        if (pos.x != 0) {
            for (n = 0, offset = DAT_004dbbf8; n < 8; offset++, n++) {
                target_x = offset->x + pos.x;
                target_y = offset->y + pos.y;
                if (FUN_00423990(world, target_x, target_y) & 0xfb) {
                    continue;
                }
                FUN_00409990(world, target_x, target_y, &kind, &cell_index);
                if (kind == 1) {
                    continue;
                }
                entry = FUN_00425e10(world, target_x, target_y);
                if (entry == 0) {
                    FUN_00425e60(world, item, count, value, target_x, target_y);
                    placed = 1;
                    DAT_004dbc38[DAT_004dbc78] = target_x;
                    DAT_004dbc38[DAT_004dbc78 + 1] = target_y;
                    if (!(item->flags & 4)) {
                        DAT_004dbc7c = 1;
                    }
                    break;
                }
                if (entry->id == item->id) {
                    entry->count += count;
                    placed = 1;
                    DAT_004dbc38[DAT_004dbc78] = target_x;
                    DAT_004dbc38[DAT_004dbc78 + 1] = target_y;
                    entry->timer = 0x10;
                    if (!(item->flags & 4)) {
                        DAT_004dbc7c = 1;
                    }
                    break;
                }
            }
        }
        if (!placed) {
            DAT_004dbc38[DAT_004dbc78] = 0;
            DAT_004dbc38[DAT_004dbc78 + 1] = 0;
        }
        DAT_004dbc78 += 2;
        DAT_004dbc78 &= 0xf;
        if (placed == 1) {
            break;
        }
    }
    if (!placed) {
        FUN_00425e60(world, item, count, value, x, y);
    }
}
