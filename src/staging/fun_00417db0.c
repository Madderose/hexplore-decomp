#include "hexplore_types.h"
#include <string.h>

typedef struct Fun00417db0Inner {
    u8 pad_00[0x10];
    s32 field_10;
    u8 pad_14[0x10];
    u8 field_24;
    u8 field_25;
    u8 pad_26[0x02];
} Fun00417db0Inner;

typedef struct Fun00417db0Outer {
    u32 field_000;
    u8 pad_004[0x1dc];
    u32 field_1e0;
    u8 pad_1e4[0xc4];
    s32 field_2a8;
    s32 field_2ac;
    u8 pad_2b0[0x10c];
    u32 field_3bc;
    u8 pad_3c0[0x10];
} Fun00417db0Outer;

// @sym _DAT_0044e220 0x0044e220
extern Fun00417db0Inner DAT_0044e220[4][3];
extern Fun00417db0Outer DAT_0044e400[19];

// @hexplore 0x00417db0
// src: EXE 0x00417db0
void FUN_00417db0(void)
{
    s32 i;

    for (i = 0; i < 19; i++) {
        memset(&DAT_0044e400[i], 0, sizeof(Fun00417db0Outer));
        DAT_0044e400[i].field_000 = 0;
        DAT_0044e400[i].field_1e0 = 0;
        DAT_0044e400[i].field_2a8 = -1;
        DAT_0044e400[i].field_2ac = -1;
        DAT_0044e400[i].field_3bc = 0;
    }

    for (i = 0; i < 4; i++) {
        DAT_0044e220[i][0].field_25 = 8;
        DAT_0044e220[i][0].field_10 = -1;
        DAT_0044e220[i][0].field_24 = 2;
        DAT_0044e220[i][1].field_25 = 9;
        DAT_0044e220[i][1].field_10 = -1;
        DAT_0044e220[i][1].field_24 = 2;
        DAT_0044e220[i][2].field_25 = 10;
        DAT_0044e220[i][2].field_10 = -1;
        DAT_0044e220[i][2].field_24 = 2;
    }
}
