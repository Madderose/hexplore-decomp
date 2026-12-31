#include "hexplore_types.h"

struct Fun004199e0Entry {
    u32 flags;
    u8 reserved_004[0x0c];
    s32 id;
    u8 reserved_014[0x250];
    u32 state_flags;
    u8 reserved_268[0x168];
};

extern struct Fun004199e0Entry DAT_0044e400[4];

// @hexplore 0x004199e0
// src: EXE 0x004199e0
void FUN_004199e0(s32 index, u32 clear_mask, s32 expected_id)
{
    struct Fun004199e0Entry* entry;

    if (index >= 0 && index < 4) {
        entry = &DAT_0044e400[index];
        if (entry->id == expected_id) {
            entry->flags &= ~clear_mask;
            entry->state_flags &= ~1u;
        }
    }
}
