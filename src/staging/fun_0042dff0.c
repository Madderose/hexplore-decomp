#include "hexplore_types.h"

// @hexplore 0x0042dff0
// src: EXE 0x0042dff0
u32 FUN_0042dff0(u32** cursor)
{
    (*cursor)++;
    return (*cursor)[-1];
}
