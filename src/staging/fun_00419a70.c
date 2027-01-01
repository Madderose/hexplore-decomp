#include "hexplore_types.h"

struct Fun00419a70Entry {
    u32 flags;
    u8 reserved_004[0x128];
    s32 values[37];
    s32 value_index;
    u8 reserved_1c4[0x18];
    s32 id;
    u8 reserved_1e0[0xd0];
    s32 x;
    s32 y;
    u8 reserved_2b8[0x118];
};

extern struct Fun00419a70Entry DAT_0044e400[4];
extern void FUN_00419b00(struct Fun00419a70Entry *entry);
extern void FUN_00425660(s32 id, s32 x, s32 y, s32 value);

// @hexplore 0x00419a70
// src: EXE 0x00419a70
void FUN_00419a70(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (DAT_0044e400[i].flags & 1) {
            FUN_00419b00(&DAT_0044e400[i]);
            if (DAT_0044e400[i].flags & 0x1000) {
                FUN_00425660(DAT_0044e400[i].id, DAT_0044e400[i].x, DAT_0044e400[i].y, 3);
            } else {
                FUN_00425660(DAT_0044e400[i].id, DAT_0044e400[i].x, DAT_0044e400[i].y,
                    DAT_0044e400[i].values[DAT_0044e400[i].value_index]);
            }
        }
        if (DAT_0044e400[i].flags & 0x80) {
            FUN_00419b00(&DAT_0044e400[i]);
        }
    }
}
