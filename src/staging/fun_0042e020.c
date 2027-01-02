#include "hexplore_types.h"

// @hexplore 0x0042e020
// src: CRT_LIB output.obj::_get_short_arg
u16 crt_get_short_arg(u32** cursor)
{
    (*cursor)++;
    return (u16)(*cursor)[-1];
}
