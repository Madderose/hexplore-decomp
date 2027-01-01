#include "hexplore_types.h"

typedef struct Fun00418640State {
    u32 flags;
    u8 reserved_004[0x1cc];
    s32 field_1d0;
    s32 field_1d4;
    u8 reserved_1d8[0x04];
    void *field_1dc;
    u8 reserved_1e0[0x08];
    s32 field_1e8;
    s32 field_1ec;
    u32 field_1f0;
    u8 reserved_1f4[0x10];
    s32 field_204;
    s32 field_208;
    s32 field_20c;
    s32 field_210;
    s32 field_214;
    u8 reserved_218[0x98];
    s32 position_x;
    s32 position_y;
} Fun00418640State;

extern s32 FUN_0041d970(s32 group);
extern void FUN_0040a680(void *context, s32 value, s32 kind, s32 *data, s32 x, s32 y,
                         s32 mode);
extern s32 FUN_00416d50(void);

// @hexplore 0x00418640
// src: EXE 0x00418640
void FUN_00418640(Fun00418640State *state)
{
    FUN_0040a680(state->field_1dc, state->field_1d0, FUN_0041d970(2), &state->field_1d4,
                 state->position_x, state->position_y, 2);
    if ((state->flags & 2) == 0 && (state->flags & 0x80) == 0) {
        s32 action = state->field_1e8;

        if (action != 3 && action != 8 && action != 4 && action != 9 && action != 5 &&
            action != 10 && action != 6) {
            state->field_1e8 = 6;
            state->field_1f0 |= 1;
            state->field_1ec = 0;
            state->field_204 = 0;
            state->field_208 = 0;
            state->field_20c = 0;
            state->field_210 = 0;
            state->field_214 = FUN_00416d50();
        }
    }
}
