#include <stdio.h>

#include "hexplore_types.h"

void FUN_00430720(FILE* stream);

// @hexplore 0x00430460
// src: CRT_LIB ungetc.obj::_ungetc
// Behaves as the C runtime ungetc.
s32 crt_ungetc(s32 ch, FILE* str)
{
    FILE* stream;

    stream = str;
    if ((ch != EOF) &&
        ((stream->_flag & _IOREAD) ||
         ((stream->_flag & _IORW) && !(stream->_flag & _IOWRT)))) {
        if (stream->_base == NULL) {
            FUN_00430720(stream);
        }
        if (stream->_ptr == stream->_base) {
            if (stream->_cnt) {
                return EOF;
            }
            stream->_ptr++;
        }
        if (stream->_flag & _IOSTRG) {
            if (*--stream->_ptr != (char)ch) {
                ++stream->_ptr;
                return EOF;
            }
        } else {
            *--stream->_ptr = (char)ch;
        }
        stream->_cnt++;
        stream->_flag &= ~_IOEOF;
        stream->_flag |= _IOREAD;
        return (0xff & ch);
    }
    return EOF;
}
