#include "hexplore_types.h"

// @hexplore 0x0042dff0
// src: CRT_LIB output.obj::_get_int_arg
u32 crt_get_int_arg(u32** cursor)
{
    (*cursor)++;
    return (*cursor)[-1];
}
