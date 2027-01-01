#include "hexplore_types.h"

typedef struct Fun004026c0Entity {
    u32 flags_00;
    u32 flags_04;
    u8 unknown_08[0x30];
    s32 field_38;
    u8 unknown_3c[0x1c];
    s32 field_58;
    u8 unknown_5c[0x28];
    u32 flags_84;
    u8 unknown_88[0xdc];
} Fun004026c0Entity;

typedef struct Fun004026c0Group {
    u8 unknown_00[0x04];
    s32 active;
    u8 unknown_08[0x64];
    Fun004026c0Entity* entities;
    s32 entity_count;
    u8 unknown_74[0x94];
} Fun004026c0Group;

extern s32 DAT_004ddf08;
extern Fun004026c0Group DAT_004dbd00[];

extern s32 FUN_00419960(Fun004026c0Group* group);
extern void FUN_00402780(Fun004026c0Entity* entity, Fun004026c0Group* group);
extern s32 FUN_00416d70(void);
extern void FUN_00401760(Fun004026c0Group* group, Fun004026c0Entity* entity);

// @hexplore 0x004026c0
// src: EXE 0x004026c0
void FUN_004026c0(void)
{
    s32 group_index;
    s32 entity_index;
    Fun004026c0Group* group;
    Fun004026c0Entity* entity;

    group = DAT_004dbd00;
    for (group_index = 0; group_index < DAT_004ddf08; group_index++) {
        if (group->active != 0 && FUN_00419960(group) != 0) {
            entity = group->entities;
            for (entity_index = 0; entity_index < group->entity_count; entity_index++) {
                entity->flags_84 &= ~4u;
                if (entity->flags_00 & 1u) {
                    FUN_00402780(entity, group);
                } else if (!(entity->flags_04 & 8u) && entity->field_38 != 0) {
                    if (entity->field_58 + entity->field_38 * 100 <= FUN_00416d70()) {
                        FUN_00401760(group, entity);
                    }
                }
                entity++;
            }
        }
        group++;
    }
}
