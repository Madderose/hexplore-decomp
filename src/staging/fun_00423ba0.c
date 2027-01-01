#include "hexplore_types.h"

struct Fun00423ba0Grid {
    u8 reserved_00[0x04];
    s32 active;
    u8 reserved_08[0x1c];
    u8 *data;
    u8 *mask;
    u8 reserved_2c[0x5c];
    s32 width;
    s32 height;
};

struct Fun00423ba0Command {
    u8 reserved_00[0x14];
    struct Fun00423ba0Grid *grid;
    s32 type;
    u8 match;
    u8 reserved_1d[0x03];
    s32 operation;
    s32 x;
    s32 y;
    s32 value;
};

extern u8 FUN_00423990(struct Fun00423ba0Grid *grid, s32 x, s32 y);
extern u8 FUN_004238d0(struct Fun00423ba0Grid *grid, s32 x, s32 y, u8 value);

// @hexplore 0x00423ba0
// src: EXE 0x00423ba0
void FUN_00423ba0(struct Fun00423ba0Command *command)
{
    struct Fun00423ba0Grid *grid;
    u8 *data;
    u8 *mask;
    s32 count;
    s32 pixel;

    if (command->grid->active == 0) {
        return;
    }
    if (command->type == 0) {
        pixel = FUN_00423990(command->grid, command->x, command->y);
        switch (command->operation) {
        case 0:
            pixel = command->value;
            break;
        case 1:
            pixel |= command->value;
            break;
        case 2:
            pixel ^= command->value;
            break;
        default:
            return;
        }
        FUN_004238d0(command->grid, command->x, command->y, (u8)pixel);
    }
    if (command->type == 6) {
        grid = command->grid;
        data = grid->data;
        mask = grid->mask;
        for (count = grid->width * grid->height; count != 0; count--) {
            if (*mask == command->match) {
                switch (command->operation) {
                case 0:
                    *data = (u8)command->x;
                    break;
                case 1:
                    *data |= (u8)command->x;
                    break;
                case 2:
                    *data ^= (u8)command->x;
                    break;
                default:
                    return;
                }
            }
            mask++;
            data++;
        }
    }
}
