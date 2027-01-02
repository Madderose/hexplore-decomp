#include "hexplore_types.h"
#include <string.h>

typedef struct Fun0042c3e0Float {
    s32 sign;
    s32 decpt;
    s32 flag;
    char *mantissa;
} Fun0042c3e0Float;

extern char DAT_004e61d0;
extern s32 DAT_004e61d4;
extern char DAT_004e6578;
extern Fun0042c3e0Float *DAT_004eb600;

extern Fun0042c3e0Float *FUN_004300c0(f64 value);
extern void FUN_00430030(char *buf, s32 digits, Fun0042c3e0Float *number);
extern void FUN_0042c660(char *text, s32 distance);

// @hexplore 0x0042c3e0
// src: CRT_LIB cvt.obj::__cftof
// Fixed notation float to text, same shape as the C runtime formatter.
char *crt_cftof(f64 *value, char *buf, s32 precision)
{
    Fun0042c3e0Float *number;
    char *p;
    s32 zeros;

    if (DAT_004e61d0) {
        number = DAT_004eb600;
        p = buf + (number->sign == '-');
        if (DAT_004e61d4 == precision) {
            p += DAT_004e61d4;
            p[0] = '0';
            p[1] = '\0';
        }
    } else {
        number = FUN_004300c0(*value);
        FUN_00430030(buf + (number->sign == '-'), precision + number->decpt, number);
    }
    p = buf;
    if (number->sign == '-') {
        *p++ = '-';
    }
    if (number->decpt <= 0) {
        FUN_0042c660(p, 1);
        *p++ = '0';
    } else {
        p += number->decpt;
    }
    if (precision > 0) {
        FUN_0042c660(p, 1);
        *p++ = DAT_004e6578;
        if (number->decpt < 0) {
            zeros = DAT_004e61d0 ? -number->decpt
                                 : (-number->decpt < precision ? -number->decpt : precision);
            FUN_0042c660(p, zeros);
            memset(p, '0', zeros);
        }
    }
    return buf;
}
