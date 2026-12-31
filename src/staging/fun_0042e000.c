#include "hexplore_types.h"

// @hexplore 0x0042e000
// src: EXE 0x0042e000
u64 FUN_0042e000(u64** cursor)
{
    (*cursor)++;
    return (*cursor)[-1];
}
