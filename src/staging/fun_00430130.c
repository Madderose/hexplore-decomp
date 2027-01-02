#include "hexplore_types.h"

struct Fun00430130Ext {
    u32 mant_lo;
    u32 mant_hi;
    u16 exponent;
};

// @hexplore 0x00430130
// src: CRT_LIB cfout.obj::___dtold
void crt_dtold(struct Fun00430130Ext* result, const f64* source)
{
    u16 sign;
    u16 exponent;
    u32 mant_hi;
    u32 mant_lo;
    u32 integer_bit = 0x80000000;

    exponent = (u16)((((const u16*)source)[3] & 0x7ff0) >> 4);
    sign = (u16)(((const u16*)source)[3] & 0x8000);
    mant_hi = ((const u32*)source)[1] & 0xfffff;
    mant_lo = ((const u32*)source)[0];

    switch (exponent) {
    case 0x7ff:
        exponent = 0x7fff;
        break;
    case 0:
        if (mant_hi == 0 && mant_lo == 0) {
            result->mant_lo = result->mant_hi = result->exponent = 0;
            return;
        }
        exponent += 0x3c01;
        integer_bit = 0;
        break;
    default:
        exponent += 0x3c00;
        break;
    }

    result->mant_hi = integer_bit | (mant_hi << 11) | (mant_lo >> 21);
    result->mant_lo = mant_lo << 11;

    while ((result->mant_hi & 0x80000000) == 0) {
        result->mant_hi = (result->mant_hi << 1)
            | ((result->mant_lo & 0x80000000) ? 1 : 0);
        result->mant_lo <<= 1;
        exponent--;
    }
    exponent |= sign;
    result->exponent = exponent;
}
