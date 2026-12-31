#include "hexplore_types.h"

struct Fun00426530Slot {
    s32 index;
    s32 value;
    s32 reserved_008;
};

struct Fun00426530Entry {
    u8 reserved_000[0x35c];
    struct Fun00426530Slot slots[8];
    s32 field_3bc;
    u8 reserved_3c0[0x10];
};

struct Fun00426530Record {
    u32 flags;
    u8 reserved_004[0x38];
};

extern struct Fun00426530Entry DAT_0044e400[4];
extern struct Fun00426530Record DAT_004d70f4[];

// @hexplore 0x00426530
// src: EXE 0x00426530
/* Declaration order below steers which of the outer pointer or counter spills. */
void FUN_00426530(void)
{
    struct Fun00426530Slot* slot;
    struct Fun00426530Entry* entry;
    s32 i;
    s32 j;

    entry = DAT_0044e400;
    for (i = 4; i != 0; i--) {
        slot = entry->slots;
        j = 8;
        do {
            if (DAT_004d70f4[slot->index].flags & 0x8000) {
                slot->value = 0;
            }
            slot++;
        } while (--j);
        entry->field_3bc = 0;
        entry++;
    }
}
