#include "hexplore_types.h"

struct Fun0040dab0Entry {
    u8 pad_00[0x20];
    s32 field_20;
    u8 pad_24[0x48];
};

extern struct Fun0040dab0Entry DAT_004ddf18[];
extern void FUN_0040ca60(struct Fun0040dab0Entry *entry);

// @hexplore 0x0040dab0
// src: EXE 0x0040dab0
void FUN_0040dab0(s32 arg0, s32 target)
{
    struct Fun0040dab0Entry *entry;
    s32 count;

    (void)arg0;
    entry = DAT_004ddf18;
    for (count = 0; count < 0x12c; count++) {
        if (target - entry->field_20 == -500) {
            FUN_0040ca60(entry);
        }
        entry++;
    }
}
