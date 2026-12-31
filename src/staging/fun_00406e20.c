#include "hexplore_types.h"

struct Fun00406e20State {
    u8 reserved_00[0x20];
    s32 target;
    s32 current;
    s32 pending;
};

extern void FUN_00421380(s32 target, s32 value);

// @hexplore 0x00406e20
// src: EXE 0x00406e20
void FUN_00406e20(struct Fun00406e20State* state)
{
    if (state->current != state->pending) {
        state->current = state->pending;
        FUN_00421380(state->target, state->pending);
    }
}
