#include "hexplore_types.h"

// @hexplore 0x0042e000
// src: CRT_LIB output.obj::_get_int64_arg
u64 crt_get_int64_arg(u64** cursor)
{
    (*cursor)++;
    return (*cursor)[-1];
}
