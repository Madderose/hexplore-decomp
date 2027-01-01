#include "hexplore_types.h"

struct Fun00403e40Command {
    s16 type;
    s16 target;
    s16 args[7];
};

struct Fun00403e40Target {
    u8 reserved_000[0x108];
};

struct Fun00403e40World {
    u8 reserved_00[0x34];
    struct Fun00403e40Command *commands;
};

struct Fun00403e40Actor {
    u8 reserved_000[0x08];
    s32 field_08;
    u8 reserved_00c[0x68];
    struct Fun00403e40World *world;
    u8 reserved_078[0xd4];
    s32 command_count;
    s32 command_base;
    u8 reserved_154[0x0e];
    u8 command_index;
};

struct Fun00403e40Event {
    s32 in_use;
    s32 type;
    struct Fun00403e40World *world;
    s32 field_0c;
    s32 field_10;
    struct Fun00403e40Target *target;
    s32 args[7];
};

extern struct Fun00403e40Target DAT_004dbd00[];
extern struct Fun00403e40Event *FUN_0040e9b0(void);

// @hexplore 0x00403e40
// src: EXE 0x00403e40
struct Fun00403e40Command *FUN_00403e40(struct Fun00403e40Actor *actor)
{
    struct Fun00403e40Command *command;
    struct Fun00403e40Event *event;
    s32 remaining;
    s32 count;
    s32 stop_here;

    count = actor->command_count;
    if (actor->command_index >= count) {
        actor->command_index = 0;
    }
    command = &actor->world->commands[actor->command_base + actor->command_index];
    remaining = count - actor->command_index;
    while (remaining) {
        switch (command->type) {
        case 13:
            stop_here = command->args[0] == 0;
            break;
        default:
            stop_here = 0;
            break;
        }
        if (stop_here) {
            return command;
        }
        remaining--;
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
        command++;
        actor->command_index++;
        if (!remaining) {
            actor->command_index = 0;
            command = &actor->world->commands[actor->command_base];
            remaining = count;
        }
    }
    return 0;
}
