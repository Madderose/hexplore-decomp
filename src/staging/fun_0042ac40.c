#include "hexplore_types.h"

struct Fun0042ac40State {
    s32 mode;
    u32 count;
};

extern u32 FUN_00421d70(u32 low, u32 high);

// @hexplore 0x0042ac40
// src: EXE 0x0042ac40
u32 FUN_0042ac40(const struct Fun0042ac40State* state, u32 index)
{
    if (state->mode != 1) {
        index++;
        return index < state->count ? index : 0;
    }
    return FUN_00421d70(0, state->count - 1);
}
