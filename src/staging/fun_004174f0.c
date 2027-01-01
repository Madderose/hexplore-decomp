#include "hexplore_types.h"

struct Fun004174f0Item {
    u32 flags;
    u32 state;
    u8 reserved_08[0x08];
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1c;
    s32 field_20;
    s32 field_24;
    u8 reserved_28[0x14];
    s32 handle;
    u8 reserved_40[0x34];
    s16 field_74;
    u8 reserved_76[0x0b];
    u8 field_81;
    u8 field_82;
    u8 reserved_83[0x05];
};

struct Fun004174f0Object {
    u8 reserved_00[0x50];
    struct Fun004174f0Item *items;
    s32 item_count;
    u8 reserved_58[0xb0];
};

extern s32 DAT_0044e21c;
extern s32 DAT_004ddf08;
extern struct Fun004174f0Object DAT_004dbd00[];

extern s32 FUN_00416d70(void);
extern s32 FUN_00419960(struct Fun004174f0Object *object);
extern void FUN_0040a8d0(struct Fun004174f0Object *object, s32 *handle, s32 x, s32 y);
extern void FUN_00417680(struct Fun004174f0Object *object, struct Fun004174f0Item *item);
extern void FUN_004177a0(struct Fun004174f0Object *object, struct Fun004174f0Item *item);

// @hexplore 0x004174f0
// src: EXE 0x004174f0
void FUN_004174f0(void)
{
    s32 now;
    s32 i;
    s32 j;
    struct Fun004174f0Object *object;
    struct Fun004174f0Item *item;

    now = FUN_00416d70();
    DAT_0044e21c++;
    if (DAT_0044e21c == 3) {
        DAT_0044e21c = 0;
    }

    object = DAT_004dbd00;
    for (i = 0; i < DAT_004ddf08; object++, i++) {
        if (!FUN_00419960(object)) {
            continue;
        }
        item = object->items;
        if (item == 0) {
            continue;
        }
        for (j = 0; j < object->item_count; item++, j++) {
            if (item->flags == 0) {
                continue;
            }
            if (item->handle != -1 && !(item->state & 4)) {
                FUN_0040a8d0(object, &item->handle, item->field_81, item->field_82);
            }
            if (item->field_74 <= item->field_24) {
                if (item->flags & 2) {
                    FUN_004177a0(object, item);
                }
            } else {
                if ((item->flags & 1) && item->field_10 * 100 + item->field_1c < now) {
                    FUN_00417680(object, item);
                }
            }
            if (item->field_10 + item->field_14 != 0) {
                if (item->flags & 1) {
                    if (item->field_10 != 0 && item->field_10 * 100 + item->field_1c < now) {
                        item->field_24 = 0;
                        item->field_18 &= 0xc00;
                        FUN_00417680(object, item);
                        item->field_20 = 0;
                    }
                } else {
                    if (item->field_14 != 0 && item->field_14 * 100 + item->field_1c < now) {
                        item->field_24 += item->field_74;
                        FUN_004177a0(object, item);
                    }
                }
            }
        }
    }
}
