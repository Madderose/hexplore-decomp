#include "hexplore_types.h"

struct Fun00419960Record {
    s32 id;
    u8 reserved_04[0x3cc];
};

extern struct Fun00419960Record DAT_0044e5dc[4];

// @hexplore 0x00419960
// src: EXE 0x00419960
s32 FUN_00419960(s32 id)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (DAT_0044e5dc[i].id == id) {
            return 1;
        }
    }
    return 0;
}
