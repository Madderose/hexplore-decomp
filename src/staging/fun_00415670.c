#include "hexplore_types.h"

struct Fun00415670Slot {
    s32 index;
    s32 value;
    s32 reserved_008;
};

struct Fun00415670Entry {
    u32 flags;
    u8 reserved_004[0x358];
    struct Fun00415670Slot slots[8];
    u8 reserved_3bc[0x14];
};

struct Fun00415670Record {
    u32 flags;
    u8 reserved_004[0x38];
};

extern struct Fun00415670Entry DAT_0044e400[4];
extern struct Fun00415670Record DAT_004d70f4[];
extern s32 FUN_0041dc60(struct Fun00415670Entry* entry, s32 slot_index);

// @hexplore 0x00415670
// src: EXE 0x00415670
void FUN_00415670(void)
{
    struct Fun00415670Entry* entry;
    s32 i;

    entry = DAT_0044e400;
    for (i = 0; i < 4; i++, entry++) {
        if (entry->flags && (entry->flags & 1) && (entry->flags & 4) && !(entry->flags & 0x1000)) {
            struct Fun00415670Slot* slot = entry->slots;
            s32 j;

            for (j = 0; j < 8; slot++, j++) {
                if (slot->value &&
                    (DAT_004d70f4[slot->index].flags & 0x40) &&
                    FUN_0041dc60(entry, j)) {
                    break;
                }
            }
        }
    }
}
