#include <stdio.h>
#include "hexplore_types.h"

/* MSVC stdio stream buffer setup: 4 KiB heap buffer, else the 2 byte charbuf. */

extern s32 DAT_004e6b80;
extern s32 FUN_0042bae0(u32 value);

// @hexplore 0x00430720
// src: CRT_LIB _getbuf.obj::__getbuf
void crt_getbuf(FILE* str)
{
    FILE* stream;

    DAT_004e6b80++;
    stream = str;
    if (stream->_base = (char*)FUN_0042bae0(0x1000)) {
        stream->_flag |= 8;
        stream->_bufsiz = 0x1000;
    } else {
        stream->_flag |= 4;
        stream->_base = (char*)&stream->_charbuf;
        stream->_bufsiz = 2;
    }
    stream->_ptr = stream->_base;
    stream->_cnt = 0;
}
