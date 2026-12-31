#include "hexplore_types.h"

struct Fun0042ad00Entry {
    s32 field_00;
    s32 field_04;
    s32 field_08;
    u32 count;
    u8 reserved_10[0x14];
    s32 items[5];
    s32 timers[5];
    u8 reserved_4c[0x04];
    s32 active;
};

// @sym _DAT_004eb2b8 0x004eb2b8
extern struct Fun0042ad00Entry DAT_004eb2b8[10];
extern void FUN_00422970(s32);

static __inline void clear_one(s32 i)
{
    u32 j;
    s32* p;

    if (DAT_004eb2b8[i].active != 0) {
        j = 0;
        if (DAT_004eb2b8[i].count != 0) {
            p = DAT_004eb2b8[i].items;
            do {
                s32 handle = *p;
                if (handle != -1) {
                    FUN_00422970(handle);
                }
                p++;
                j++;
            } while (j < DAT_004eb2b8[i].count);
        }
    }
    DAT_004eb2b8[i].active = 0;
}

// @hexplore 0x0042ad00
// src: EXE 0x0042ad00
s32 FUN_0042ad00(void)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        clear_one(i);
    }
    return 0;
}
