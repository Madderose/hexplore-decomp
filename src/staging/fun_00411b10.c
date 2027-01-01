#include "hexplore_types.h"

struct Fun00411b10Item {
    u32 flags;
    u8 reserved_04[0x24];
    s32 handle;
    u8 reserved_2c[4];
    s32 x;
    s32 y;
    u8 reserved_38[0x24];
    s32 start_time;
};

struct Fun00411b10Object {
    u8 reserved_00[0x64];
    struct Fun00411b10Item* items;
    s32 item_count;
    u8 reserved_6c[0x9c];
};

extern struct Fun00411b10Object DAT_004dbd00[];
extern s32 DAT_004ddf08;

extern s32 FUN_00416d70(void);
extern s32 FUN_00419960(struct Fun00411b10Object* object);
extern void FUN_0040a8d0(struct Fun00411b10Object* object, s32* handle, s32 x, s32 y);

// @hexplore 0x00411b10
// src: EXE 0x00411b10
void FUN_00411b10(void)
{
    struct Fun00411b10Object* object = DAT_004dbd00;
    struct Fun00411b10Item* item;
    s32 now;
    s32 i;
    s32 j;

    now = FUN_00416d70();

    for (i = 0; i < DAT_004ddf08; object++, i++) {
        if (FUN_00419960(object) == 0) {
            continue;
        }
        item = object->items;
        if (item == 0) {
            continue;
        }
        for (j = 0; j < object->item_count; item++, j++) {
            if (item->flags != 0 && (item->flags & 2)) {
                if (item->handle != -1) {
                    FUN_0040a8d0(object, &item->handle, item->x, item->y);
                }
                if (item->start_time + 1000 < now) {
                    item->flags &= ~2;
                }
            }
        }
    }
}
