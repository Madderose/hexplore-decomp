#include "hexplore_types.h"

struct Fun00421cd0Entry {
    void* data;
    u32 count;
    s32 field_08;
    s32 field_0c;
};

extern struct Fun00421cd0Entry DAT_004eafc8[25];

// @hexplore 0x00421cd0
// src: EXE 0x00421cd0
s32 FUN_00421cd0(void* data, u32 size, s32 tag)
{
    s32 index;

    if (data == 0 || size == 0 || tag == -1) {
        return -1;
    }

    for (index = 0; index < 25; index++) {
        if (DAT_004eafc8[index].data == 0) {
            break;
        }
    }

    if (index == 25) {
        return -1;
    }

    DAT_004eafc8[index].count = size >> 4;
    DAT_004eafc8[index].data = data;
    DAT_004eafc8[index].field_0c = tag;
    return index;
}
