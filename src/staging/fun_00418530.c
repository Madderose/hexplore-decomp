#include "hexplore_types.h"

typedef struct Fun00418530Link {
    u8 reserved_00[0x04];
    s32 record_index;
} Fun00418530Link;

typedef struct Fun00418530State {
    u32 flags;
    u8 reserved_004[0x1e4];
    s32 field_1e8;
    s32 field_1ec;
    u32 field_1f0;
    u8 reserved_1f4[0x0c];
    s32 field_200;
    s32 field_204;
    s32 field_208;
    s32 field_20c;
    s32 field_210;
    s32 field_214;
    u8 reserved_218[0x140];
    Fun00418530Link *field_358;
} Fun00418530State;

typedef struct Fun00418530Record {
    s32 type_index;
    u8 reserved_04[0x38];
} Fun00418530Record;

typedef struct Fun00418530TypeInfo {
    u32 flags;
    u8 reserved_04[0x5c];
} Fun00418530TypeInfo;

extern Fun00418530Record DAT_004d7104[];
extern Fun00418530TypeInfo DAT_004401a8[];
extern s32 FUN_00416d50(void);

// @hexplore 0x00418530
// src: EXE 0x00418530
void FUN_00418530(Fun00418530State *state, s32 value, s32 mode)
{
    if ((state->flags & 2) == 0) {
        if (mode == -1) {
            if (state->field_358 != 0) {
                Fun00418530TypeInfo *info =
                    &DAT_004401a8[DAT_004d7104[state->field_358->record_index].type_index];

                if (info->flags & 0x20) {
                    state->field_1e8 = 8;
                    if (info->flags & 0x800) {
                        state->field_1e8 = 9;
                    }
                    if (info->flags & 0x1000) {
                        state->field_1e8 = 10;
                    }
                } else {
                    state->field_1e8 = 3;
                    if (info->flags & 0x800) {
                        state->field_1e8 = 4;
                    }
                    if (info->flags & 0x1000) {
                        state->field_1e8 = 5;
                    }
                }
            } else {
                state->field_1e8 = 3;
            }
        } else {
            state->field_1e8 = mode;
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
