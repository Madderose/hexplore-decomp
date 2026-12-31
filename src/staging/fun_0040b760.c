#include "hexplore_types.h"

extern u32 DAT_00440140;

// @hexplore 0x0040b760
// src: EXE 0x0040b760
u32 FUN_0040b760(u32 new_value)
{
    u32 prev_value = DAT_00440140;
    DAT_00440140 = new_value;
    return prev_value;
}
