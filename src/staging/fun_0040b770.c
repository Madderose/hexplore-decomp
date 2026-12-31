#include "hexplore_types.h"

extern u32 DAT_00440144;

// @hexplore 0x0040b770
// src: EXE 0x0040b770
u32 FUN_0040b770(u32 new_value)
{
    u32 prev_value = DAT_00440144;
    DAT_00440144 = new_value;
    return prev_value;
}
