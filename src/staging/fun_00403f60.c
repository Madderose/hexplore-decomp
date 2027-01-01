#include "hexplore_types.h"

struct Fun00403f60Entity {
    u32 flags;
    u8 reserved_04[0x50];
    s32 state;
    u32 timestamp;
    s32 field_5c;
    u8 reserved_60[0x14];
    s32 field_74;
    u8 reserved_78[0xec];
};

struct Fun00403f60Holder {
    u8 reserved_00[0x6c];
    struct Fun00403f60Entity *entities;
};

struct Fun00403f60Cmd {
    u8 reserved_00[0x0c];
    s32 default_type;
    s32 default_index;
    struct Fun00403f60Holder *holder;
    s32 type;
    s32 index;
    s32 pos_x;
    s32 pos_y;
    s32 field_28;
};

extern u32 FUN_00416d70(void);
extern void FUN_00404bf0(s32 id, struct Fun00403f60Entity *entity, s32 x, s32 y);

// @hexplore 0x00403f60
// src: EXE 0x00403f60
void FUN_00403f60(struct Fun00403f60Cmd *cmd)
{
    if (cmd->type == 0) {
        cmd->type = cmd->default_type;
        cmd->index = cmd->default_index;
    }
    if (cmd->type == 7) {
        struct Fun00403f60Entity *entity = &cmd->holder->entities[cmd->index];

        if ((entity->flags & 1) != 0) {
            entity->state = 6;
            entity->timestamp = FUN_00416d70();
            entity->field_5c = cmd->field_28;
            FUN_00404bf0(entity->field_74, entity, cmd->pos_x << 4, cmd->pos_y << 4);
        }
    }
}
