#include "hexplore_types.h"

// @hexplore 0x0042e020
// src: EXE 0x0042e020
u16 FUN_0042e020(u32** cursor)
{
    (*cursor)++;
    return (u16)(*cursor)[-1];
}
