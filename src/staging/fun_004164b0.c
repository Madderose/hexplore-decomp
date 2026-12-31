#include "hexplore_types.h"

struct Fun004164b0State {
    u8 reserved_00[0x1c];
    u32 field_1c;
};

// @hexplore 0x004164b0
// src: EXE 0x004164b0
void FUN_004164b0(struct Fun004164b0State* state, u32 value)
{
    if (state != 0) {
        state->field_1c = value;
    }
}
