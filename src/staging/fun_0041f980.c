#include "hexplore_types.h"

extern u32 DAT_004ea3cc;

// @hexplore 0x0041f980
// src: EXE 0x0041f980
u32 FUN_0041f980(u32 new_value)
{
    u32 prev_value = DAT_004ea3cc;
    DAT_004ea3cc = new_value;
    return prev_value;
}
