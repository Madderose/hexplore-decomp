#include "hexplore_types.h"
#include <stdio.h>
#include <stdlib.h>
#include <io.h>
#include <string.h>
#include <errno.h>

/* The header set above affects register allocation under this compiler. */

extern s32 FUN_00431d30(FILE* stream);
extern void FUN_00432250(FILE* stream);
extern s32 FUN_0042e030(s32 file);
extern void FUN_0042bb60(void* mem);

// @hexplore 0x00432170
// src: CRT_LIB fclose.obj::_fclose
s32 crt_fclose(FILE* str)
{
    FILE* stream;
    s32 result = -1;

    stream = str;

    if (stream->_flag & 0x40) {
        stream->_flag = 0;
        return -1;
    }

    if (stream->_flag & 0x83) {
        result = FUN_00431d30(stream);
        FUN_00432250(stream);
        if (FUN_0042e030(stream->_file) < 0) {
            result = -1;
        } else if (stream->_tmpfname != NULL) {
            FUN_0042bb60(stream->_tmpfname);
            stream->_tmpfname = NULL;
        }
    }

    stream->_flag = 0;
    return result;
}
