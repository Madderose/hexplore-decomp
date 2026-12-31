#include "hexplore_types.h"

struct Fun00417ec0Entry {
    u8 data[0x3d0];
};

extern struct Fun00417ec0Entry DAT_0044e400[4];
extern void FUN_00417e40(struct Fun00417ec0Entry* entry);

// @hexplore 0x00417ec0
// src: EXE 0x00417ec0
void FUN_00417ec0(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        FUN_00417e40(&DAT_0044e400[i]);
    }
}
