#include "hexplore_types.h"
#include <string.h>

typedef struct Fun004214f0Entry {
    void* ptr;
    u32 field_04;
    u32 count;
} Fun004214f0Entry;

extern Fun004214f0Entry DAT_004d5de0[4];
extern void* FUN_004157d0(u32 size, u32 tag);

// @hexplore 0x004214f0
// src: EXE 0x004214f0
void FUN_004214f0(s32 count)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        DAT_004d5de0[i].ptr = FUN_004157d0(count * 0x18, 0x800e);
        DAT_004d5de0[i].field_04 = 0;
        DAT_004d5de0[i].count = count;
        memset(DAT_004d5de0[i].ptr, 0, count * 0x18);
    }
}
