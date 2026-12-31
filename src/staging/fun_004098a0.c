#include "hexplore_types.h"

struct Fun004098a0State {
    u8 reserved_00[0xc4];
    u32 flags;
    s32 value;
};

extern s32 FUN_00416d70(void);

// @hexplore 0x004098a0
// src: EXE 0x004098a0
void FUN_004098a0(struct Fun004098a0State* state)
{
    state->flags |= 3u;
    state->value = FUN_00416d70();
}
