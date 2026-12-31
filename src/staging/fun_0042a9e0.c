#include "hexplore_types.h"

typedef struct Fun0042a9e0Source {
    u8 unknown_00[4];
    u32 field_04;
} Fun0042a9e0Source;

typedef struct Fun0042a9e0Slot {
    Fun0042a9e0Source* source;
    u32 field_04_div_8;
} Fun0042a9e0Slot;

extern Fun0042a9e0Slot DAT_004eb268[10];

// @hexplore 0x0042a9e0
// src: EXE 0x0042a9e0
s32 FUN_0042a9e0(Fun0042a9e0Source* source, void* required)
{
    s32 index;

    if (source != 0 && required != 0) {
        for (index = 0; index < 10; index++) {
            if (DAT_004eb268[index].source == 0) {
                break;
            }
        }
        if (index == 10) {
            return -1;
        }
        DAT_004eb268[index].source = source;
        DAT_004eb268[index].field_04_div_8 = source->field_04 >> 3;
        return index;
    }
    return -1;
}
