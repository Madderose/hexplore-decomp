/* Unused here, but MSVC 4.1 only emits the original compare operand order with it included. */
#include <string.h>
#include "hexplore_types.h"

struct Fun00426310Item {
    u8 reserved_00[0x04];
    s32 field_04;
    s32 field_08;
    u16 id;
    u16 x;
    u16 y;
    u8 reserved_12[0x02];
};

struct Fun00426310Entity {
    u8 reserved_00[0x38];
    struct Fun00426310Item *items;
    s32 item_count;
    u8 reserved_40[0xc8];
};

struct Fun00426310Info {
    u32 flags;
    u8 reserved_04[0x0c];
    s32 field_10;
    u8 reserved_14[0x28];
};

extern s32 DAT_004ddf08;
extern struct Fun00426310Entity DAT_004dbd00[];
extern struct Fun00426310Info DAT_004d70f4[];

extern s32 FUN_00419960(struct Fun00426310Entity *entity);
extern s32 FUN_00426430(struct Fun00426310Entity *entity, s32 x0, s32 y0, s32 x1, s32 y1);
extern void FUN_00423950(struct Fun00426310Entity *entity, s32 x, s32 y, s32 flags);
extern void FUN_0040e090(struct Fun00426310Entity *entity, s32 param1, s32 param2,
                         u32 flags, s32 x0, s32 y0, s32 x1, s32 y1,
                         s32 p8, s32 p9, s32 p10, s32 p11, s32 p12);

// @hexplore 0x00426310
// src: EXE 0x00426310
void FUN_00426310(void)
{
    struct Fun00426310Entity *entity;
    s32 j;
    s32 i;
    struct Fun00426310Item *item;

    entity = DAT_004dbd00;
    for (i = 0; i < DAT_004ddf08; entity++, i++) {
        if (FUN_00419960(entity)) {
            item = entity->items;
            for (j = 0; j < entity->item_count; j++) {
                if (item->id != 0xffff && (DAT_004d70f4[item->id].flags & 0x200)) {
                    if (FUN_00426430(entity, item->x - 1, item->y - 1, item->x + 1, item->y + 1)
                        || item->field_08 == 1) {
                        FUN_00423950(entity, item->x, item->y, 0x80);
                        FUN_0040e090(entity, DAT_004d70f4[item->id].field_10, item->field_04,
                                     0x30000000, item->x, item->y, item->x, item->y,
                                     0, 0, 0, 0, 0);
                        item->id = 0xffff;
                    }
                }
                item++;
            }
        }
    }
}
