#include "hexplore_types.h"

struct Fun00404140Command {
    s16 type;
    s16 target;
    s16 args[7];
};

struct Fun00404140Target {
    u8 reserved_000[0x108];
};

struct Fun00404140World {
    u8 reserved_00[0x10];
    s32 field_10;
    u8 reserved_14[0x20];
    struct Fun00404140Command *commands;
};

struct Fun00404140Actor {
    u8 reserved_000[0x08];
    s32 field_08;
    u8 reserved_00c[0x68];
    struct Fun00404140World *world;
    u8 reserved_078[0xdc];
    s32 command_count;
    s32 command_base;
    u8 reserved_15c[0x07];
    u8 field_163;
};

struct Fun00404140Event {
    s32 in_use;
    s32 type;
    struct Fun00404140World *world;
    s32 field_0c;
    s32 field_10;
    struct Fun00404140Target *target;
    s32 args[7];
};

extern struct Fun00404140Target DAT_004dbd00[];
extern struct Fun00404140Event *FUN_0040e9b0(void);

// @hexplore 0x00404140
// src: EXE 0x00404140
struct Fun00404140Command *FUN_00404140(struct Fun00404140Actor *actor, u8 *step)
{
    s32 index;
    s32 run;
    s32 found = 0;
    s32 i = 0;
    s32 count;
    struct Fun00404140Command *command;
    struct Fun00404140Event *event;

    count = actor->command_count;
    command = &actor->world->commands[actor->command_base];
    for (; i < count; command++, i++) {
        if (command->type == 0x0f && actor->field_163 == command->args[2]) {
            found = 1;
            break;
        }
    }
    if (!found) {
        return 0;
    }
    command += *step;
    index = i + *step;
    if (count < index) {
        return 0;
    }
    for (; index < count; index++, command++, (*step)++) {
        run = 0;
        switch (command->type) {
        case 0x0e:
            return 0;
        case 0x0f:
            if (actor->field_163 != command->args[2]) {
                return 0;
            }
            if (command->args[3] != 0) {
                return command;
            }
            break;
        case 0x10:
            if (command->args[1] == actor->field_08 && command->target == actor->world->field_10) {
                actor->field_163 = (u8)command->args[2];
                return 0;
            }
            run = 1;
            break;
        default:
            run = 1;
            break;
        }
        if (run == 1) {
            event = FUN_0040e9b0();
            event->type = command->type;
            event->world = actor->world;
            event->field_0c = 7;
            event->field_10 = actor->field_08;
            event->target = &DAT_004dbd00[command->target];
            event->args[0] = command->args[0];
            event->args[1] = command->args[1];
            event->args[2] = command->args[2];
            event->args[3] = command->args[3];
            event->args[4] = command->args[4];
            event->args[5] = command->args[5];
            event->args[6] = command->args[6];
        }
    }
    return 0;
}
