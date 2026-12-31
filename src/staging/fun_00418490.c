#include "hexplore_types.h"

struct Fun00418490State {
    u32 flags;
    u8 unknown_004[0x2b8 - 0x004];
    s32 unknown_2b8;
    u8 unknown_2bc[0x2c4 - 0x2bc];
    s32 value;
};

extern s32 FUN_00416d70(void);

// @hexplore 0x00418490
// src: EXE 0x00418490
void FUN_00418490(struct Fun00418490State* state)
{
    state->unknown_2b8 = 0;
    state->value = FUN_00416d70();
    state->flags &= ~0x400u;
}
