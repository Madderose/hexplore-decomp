#include "hexplore_types.h"

struct Fun004098d0State {
    u8 reserved_00[0xc4];
    u32 flags;
};

// @hexplore 0x004098d0
// src: EXE 0x004098d0
void FUN_004098d0(struct Fun004098d0State* state)
{
    state->flags &= ~3u;
}
