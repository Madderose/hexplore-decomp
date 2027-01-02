#include <stdio.h>
#include <stdarg.h>
#include <string.h>

#include "hexplore_types.h"

/* Shaped like the CRT sscanf; FUN_0042c690 is the formatted input worker. */
extern int FUN_0042c690(FILE* stream, const char* format, va_list args);

// @hexplore 0x0042b010
// src: CRT_LIB sscanf.obj::_sscanf
int crt_sscanf(const char* string, const char* format, ...)
{
    va_list args;
    FILE stream;
    FILE* input = &stream;
    int result;

    va_start(args, format);
    input->_flag = _IOREAD | _IOSTRG | _IOMYBUF;
    input->_ptr = input->_base = (char*)string;
    input->_cnt = strlen(string);
    result = FUN_0042c690(input, format, args);
    return result;
}
