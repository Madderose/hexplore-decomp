#include "hexplore_types.h"

#include <string.h>

struct Fun0040e9b0Slot {
    s32 in_use;
    u32 fields[12];
};

extern struct Fun0040e9b0Slot DAT_00446050[0x78];
extern struct Fun0040e9b0Slot DAT_00446018;
extern void FUN_004169f0(s32 code);

// @hexplore 0x0040e9b0
// src: EXE 0x0040e9b0
struct Fun0040e9b0Slot* FUN_0040e9b0(void)
{
    s32 i;
    s32 found = 0;
    struct Fun0040e9b0Slot* slot = DAT_00446050;

    for (i = 0; i < 0x78; i++) {
        if (slot->in_use == 0) {
            memset(slot, 0, sizeof(*slot));
            slot->in_use = 1;
            found = 1;
            break;
        }
        slot++;
    }
    if (found == 1) {
        return slot;
    }
    FUN_004169f0(8);
    return &DAT_00446018;
}
