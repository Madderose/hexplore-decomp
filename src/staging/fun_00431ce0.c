#include <stdio.h>

#include "hexplore_types.h"

extern s32 FUN_00431db0(s32 flag);
extern s32 FUN_00431d30(FILE *stream);
extern s32 FUN_004321e0(s32 fd);

// @hexplore 0x00431ce0
// src: CRT_LIB fflush.obj::_fflush
s32 crt_fflush(FILE *stream)
{
    if (stream == NULL) {
        return FUN_00431db0(0);
    }
    if (FUN_00431d30(stream) != 0) {
        return EOF;
    }
    if (stream->_flag & 0x4000) {
        return (FUN_004321e0(stream->_file) ? EOF : 0);
    }
    return 0;
}
