#include "hexplore_types.h"

struct Fun00421d40Entry {
    u32 field_00;
    u32 reserved_04;
    u32 field_08;
    u32 reserved_0c;
};

extern struct Fun00421d40Entry DAT_004eafc8[];

// @hexplore 0x00421d40
// src: EXE 0x00421d40
s32 FUN_00421d40(s32 index)
{
    if (index != -1 && DAT_004eafc8[index].field_08 == 0) {
        DAT_004eafc8[index].field_00 = 0;
        return 0;
    }
    return -1;
}
