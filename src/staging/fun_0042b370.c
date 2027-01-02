#include <stdio.h>
#include <stdarg.h>
#include <limits.h>
#include "hexplore_types.h"

extern int FUN_0042d540(FILE* stream, const char* format, va_list arglist);
extern int FUN_0042d3f0(int value, FILE* stream);

// @hexplore 0x0042b370
// src: CRT_LIB sprintf.obj::_sprintf
int crt_sprintf(char* buffer, const char* format, ...)
{
    FILE stream;
    FILE* out = &stream;
    va_list arglist;
    int result;

    va_start(arglist, format);
    out->_flag = _IOWRT | _IOSTRG;
    out->_ptr = out->_base = buffer;
    out->_cnt = INT_MAX;
    result = FUN_0042d540(out, format, arglist);
    if (--out->_cnt >= 0) {
        *out->_ptr++ = '\0';
    } else {
        FUN_0042d3f0('\0', out);
    }
    return result;
}
