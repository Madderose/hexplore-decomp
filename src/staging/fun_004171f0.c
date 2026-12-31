#include "hexplore_types.h"

struct Fun004171f0Entry {
    s32 active;
    u8 reserved_04[0x84];
};

struct Fun004171f0State {
    u8 reserved_00[0x50];
    struct Fun004171f0Entry* entries;
    s32 count;
};

extern void FUN_00417230(struct Fun004171f0State* state, struct Fun004171f0Entry* entry);

// @hexplore 0x004171f0
// src: EXE 0x004171f0
void FUN_004171f0(struct Fun004171f0State* state)
{
    s32 i;
    struct Fun004171f0Entry* entry = state->entries;

    if (entry != 0) {
        for (i = 0; i < state->count; entry++, i++) {
            if (entry->active != 0) {
                FUN_00417230(state, entry);
            }
        }
    }
}
