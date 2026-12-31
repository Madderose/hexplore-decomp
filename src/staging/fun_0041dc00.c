#include "hexplore_types.h"

struct Fun0041dc00State {
    u8 reserved_000[0x180];
    s32 items[15];
    s32 current;
    s32 index;
    s32 count;
};

// @hexplore 0x0041dc00
// src: EXE 0x0041dc00
void FUN_0041dc00(struct Fun0041dc00State* state)
{
    state->count++;
    if (state->count >= 11) {
        state->count = 10;
    }
    if (state->count == 1) {
        state->index = 0;
        state->current = 0;
    } else if (state->index != 10) {
        state->index = state->count - 1;
        state->current = state->items[state->index];
    }
}
