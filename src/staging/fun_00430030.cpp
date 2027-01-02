#include "hexplore_types.h"

#include <string.h>

extern "C" {

struct Fun00430030StrFlt {
    s32 sign;
    s32 decpt;
    s32 flag;
    char* mantissa;
};

/* Compiled as C++ (c1xx.dll) under /O2 to match original register allocation. */
// @hexplore 0x00430030
// src: CRT_LIB _fptostr.obj::__fptostr
void crt_fptostr(char* buf, s32 digits, struct Fun00430030StrFlt* pflt)
{
    char* dst = buf;
    char* mantissa = pflt->mantissa;

    *dst++ = '0';

    while (digits > 0) {
        if (*mantissa) {
            *dst++ = *mantissa++;
        } else {
            *dst++ = '0';
        }
        digits--;
    }

    *dst = '\0';

    if (digits >= 0 && *mantissa >= '5') {
        while (*--dst == '9') {
            *dst = '0';
        }
        (*dst)++;
    }

    if (*buf == '1') {
        pflt->decpt++;
    } else {
        strcpy(buf, buf + 1);
    }
}

} /* extern "C" */
