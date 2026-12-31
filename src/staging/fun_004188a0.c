#include "hexplore_types.h"

struct Fun004188a0State {
    u32 flags;
    u8 field_004[0x1e4];
    s32 field_1e8;
    s32 field_1ec;
    u32 field_1f0;
    u8 field_1f4[0x0c];
    s32 field_200;
    s32 field_204;
    s32 field_208;
    s32 field_20c;
    s32 field_210;
    s32 field_214;
};

extern s32 FUN_00416d50(void);

// @hexplore 0x004188a0
// src: EXE 0x004188a0
void FUN_004188a0(struct Fun004188a0State* state, s32 value, s32 alternate)
{
    if ((state->flags & 2) == 0) {
        state->field_1e8 = 2;
        if (alternate != 0) {
            state->field_1e8 = 0xd;
        }
        state->field_1f0 |= 1;
        state->field_1ec = 0;
        state->field_204 = 0;
        state->field_208 = 0;
        state->field_20c = 0;
        state->field_210 = 0;
        state->field_214 = FUN_00416d50();
        state->field_200 = value;
    }
}
