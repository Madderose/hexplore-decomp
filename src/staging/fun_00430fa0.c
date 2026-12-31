#include "hexplore_types.h"

// @hexplore 0x00430fa0
// src: EXE 0x00430fa0
void FUN_00430fa0(u32* words)
{
    u32 carry0 = (words[0] & 0x80000000u) != 0;
    u32 carry1 = (words[1] & 0x80000000u) != 0;

    words[0] <<= 1;
    words[1] = (words[1] << 1) | carry0;
    words[2] = (words[2] << 1) | carry1;
}
