#include <string.h>
#include "hexplore_types.h"

typedef struct Fun0042c2a0StrFlt {
    s32 sign;
    s32 decpt;
    s32 flag;
    char *mantissa;
} Fun0042c2a0StrFlt;

extern u8 DAT_004e61d0;
extern char DAT_004e6578;
extern Fun0042c2a0StrFlt *DAT_004eb600;

extern Fun0042c2a0StrFlt *FUN_004300c0(double value);
extern void FUN_00430030(char *digits, s32 ndec, Fun0042c2a0StrFlt *strflt);
extern void FUN_0042c660(char *text, s32 offset);

// @hexplore 0x0042c2a0
// src: CRT_LIB cvt.obj::__cftoe
char *crt_cftoe(double *value, char *buf, s32 ndec, s32 caps)
{
    Fun0042c2a0StrFlt *strflt;
    char *p;
    s32 exponent;

    if (DAT_004e61d0) {
        strflt = DAT_004eb600;
        p = buf + (strflt->sign == '-');
        FUN_0042c660(p, ndec > 0);
    } else {
        strflt = FUN_004300c0(*value);
        FUN_00430030(buf + (strflt->sign == '-') + (ndec > 0), ndec + 1, strflt);
    }

    p = buf;
    if (strflt->sign == '-') {
        *p++ = '-';
    }
    if (ndec > 0) {
        *p = *(p + 1);
        *(++p) = DAT_004e6578;
    }
    p = strcpy(p + ndec + !DAT_004e61d0, "e+000");
    if (caps) {
        *p = 'E';
    }
    p++;
    if (*strflt->mantissa != '0') {
        exponent = strflt->decpt - 1;
        if (exponent < 0) {
            exponent = -exponent;
            *p = '-';
        }
        p++;
        if (exponent >= 100) {
            *p += (char)(exponent / 100);
            exponent %= 100;
        }
        p++;
        if (exponent >= 10) {
            *p += (char)(exponent / 10);
            exponent %= 10;
        }
        *++p += (char)exponent;
    }
    return buf;
}
