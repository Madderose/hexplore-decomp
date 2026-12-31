#include "hexplore_types.h"

struct Fun00425b60State {
    s32 reserved_00;
    s32 type_index;
    s32 reserved_08;
    s32 remaining;
};

struct Fun00425b60Entry {
    s32 value;
    s32 reserved_04[14];
};

extern struct Fun00425b60Entry DAT_004d7110[];

// @hexplore 0x00425b60
// src: EXE 0x00425b60
s32 FUN_00425b60(s32 unused, struct Fun00425b60State* state)
{
    if (DAT_004d7110[state->type_index].value != -1) {
        if (state->remaining > 0) {
            state->remaining--;
        }
        return state->remaining;
    }
    return -1;
}
