#include <stdio.h>
#include <stdlib.h>
#include "hexplore_types.h"

typedef struct Fun0042c4e0Value {
    s32 low;
    s32 high;
} Fun0042c4e0Value;

typedef struct Fun0042c4e0StrFlt {
    s32 sign;
    s32 decpt;
} Fun0042c4e0StrFlt;

extern Fun0042c4e0StrFlt* DAT_004eb600;
extern s32 DAT_004e61d4;
extern u8 DAT_004e61d8;

extern Fun0042c4e0StrFlt* FUN_004300c0(s32 low, s32 high);
extern void FUN_00430030(char* digits, s32 ndec, Fun0042c4e0StrFlt* strflt);
extern void FUN_0042c5c0(Fun0042c4e0Value* value, char* buf, s32 ndec);
extern void FUN_0042c590(Fun0042c4e0Value* value, char* buf, s32 ndec, s32 caps);

// @hexplore 0x0042c4e0
// src: CRT_LIB cvt.obj::__cftog
void crt_cftog(Fun0042c4e0Value* value, char* buf, s32 ndec, s32 caps)
{
    char* digits;
    Fun0042c4e0StrFlt* strflt;
    s32 rdecpt;

    DAT_004eb600 = FUN_004300c0(value->low, value->high);
    rdecpt = DAT_004eb600->decpt - 1;
    strflt = DAT_004eb600;
    DAT_004e61d4 = rdecpt;
    digits = buf + (strflt->sign == '-');
    FUN_00430030(digits, ndec, strflt);
    DAT_004e61d8 = (u8)(DAT_004eb600->decpt - 1 > DAT_004e61d4);
    DAT_004e61d4 = DAT_004eb600->decpt - 1;
    if (DAT_004e61d4 >= -4 && ndec > DAT_004e61d4) {
        if (DAT_004e61d8 != 0) {
            while (*digits++ != '\0') {
            }
            digits[-2] = '\0';
        }
        FUN_0042c5c0(value, buf, ndec);
    } else {
        FUN_0042c590(value, buf, ndec, caps);
    }
}
