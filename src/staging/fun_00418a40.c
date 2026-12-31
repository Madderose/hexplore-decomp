#include "hexplore_types.h"

struct Fun00418a40State {
    u8 reserved_00[0x1e8];
    s32 field_1e8;
    s32 field_1ec;
    u32 flags;
    u8 reserved_1f4[0x10];
    s32 field_204;
    s32 field_208;
    s32 field_20c;
    s32 field_210;
    s32 field_214;
};

extern s32 FUN_00416d50(void);

// @hexplore 0x00418a40
// src: EXE 0x00418a40
void FUN_00418a40(struct Fun00418a40State* state)
{
    state->field_1e8 = 0x0c;
    state->flags |= 1;
    state->field_1ec = 0;
    state->field_204 = 0;
    state->field_208 = 0;
    state->field_20c = 0;
    state->field_210 = 0;
    state->field_214 = FUN_00416d50();
}
