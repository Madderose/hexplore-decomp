#include <stdio.h>
#include "hexplore_types.h"

extern int FUN_0042d3f0(int ch, FILE* stream);

/* Same shape as the CRT putc macro, with the flush callee bound by address. */
#define PUT_CHAR(ch, stream) \
    (--(stream)->_cnt >= 0 ? 0xff & (*(stream)->_ptr++ = (char)(ch)) \
                           : FUN_0042d3f0((ch), (stream)))

// @hexplore 0x0042df20
// src: CRT_LIB output.obj::_write_char
void crt_write_char(int ch, FILE* stream, int* written_count)
{
    if (PUT_CHAR(ch, stream) == EOF) {
        *written_count = -1;
    } else {
        ++(*written_count);
    }
}
