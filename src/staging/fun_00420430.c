#include "hexplore_types.h"

extern void FUN_00420380(s32 level);
extern u8 DAT_004c5d70[];

// @hexplore 0x00420430
// src: EXE 0x00420430
void FUN_00420430(u8* dest, const u8* low_source, const u8* high_source, s32 level)
{
    s32 remaining;
    u32 pair;

    FUN_00420380(level);
    remaining = 0x2ee00;
    do {
        /* Statement order matters: it places the counter decrement mid-loop. */
        pair = (*high_source << 8) | *low_source;
        remaining--;
        low_source++;
        high_source++;
        *dest++ = DAT_004c5d70[pair];
    } while (remaining);
}
