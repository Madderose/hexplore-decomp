#include "hexplore_types.h"

/*
 * 12-byte long double multiply, px *= py (C runtime helper).
 * Layout: 16-bit extension, 64-bit mantissa, 16-bit sign/exponent.
 */
#pragma pack(push, 2)
typedef struct Fun00431e40Parts {
    u16 extension;
    u32 mant_lo;
    u32 mant_hi;
    u16 exponent;
} Fun00431e40Parts;
#pragma pack(pop)

typedef union Fun00431e40Ld12 {
    struct {
        u32 lo;
        u32 med;
        u32 hi;
    } ul;
    Fun00431e40Parts parts;
    u16 words[6];
    u8 bytes[12];
} Fun00431e40Ld12;

extern s32 FUN_00430f00(u32 a, u32 b, u32 *out_sum);
extern void FUN_00430fa0(u32 *words);
extern void FUN_00430fe0(u32 *words);

// @hexplore 0x00431e40
// src: CRT_LIB tenpow.obj::___ld12mul
void crt_ld12mul(Fun00431e40Ld12 *px, Fun00431e40Ld12 *py)
{
    Fun00431e40Ld12 product;
    u16 sign;
    u16 expsum;
    u16 ex;
    u16 ey;
    s32 i;
    s32 count;
    s32 poffs;
    s32 qoffs;
    u32 sticky; /* never initialised in the shipped code */
    s32 roffs;

    product.ul.lo = 0;
    product.ul.med = 0;
    product.ul.hi = 0;

    ex = px->parts.exponent;
    ey = py->parts.exponent;
    sign = (u16)((ex ^ ey) & 0x8000);
    ex &= 0x7fff;
    ey &= 0x7fff;
    expsum = (u16)(ex + ey);

    if (ex >= 0x7fff || ey >= 0x7fff || expsum > 0xbffd) {
        px->ul.med = 0;
        px->ul.lo = 0;
        px->ul.hi = sign ? 0xffff8000 : 0x7fff8000;
        return;
    }
    if (expsum <= 0x3fbf) {
        px->ul.hi = 0;
        px->ul.med = 0;
        px->ul.lo = 0;
        return;
    }
    if (ex == 0) {
        expsum++;
        if ((px->ul.hi & 0x7fffffff) == 0 && px->ul.med == 0 && px->ul.lo == 0) {
            px->parts.exponent = 0;
            return;
        }
    }
    if (ey == 0) {
        expsum++;
        if ((py->ul.hi & 0x7fffffff) == 0 && py->ul.med == 0 && py->ul.lo == 0) {
            px->ul.hi = 0;
            px->ul.med = 0;
            px->ul.lo = 0;
            return;
        }
    }

    roffs = 0;
    for (i = 0; i < 5; i++) {
        poffs = i << 1;
        qoffs = 8;

        for (count = 5 - i; count > 0; count--) {
            u32 *sum = (u32 *)&product.bytes[roffs];
            u32 term = (u32)*(u16 *)(poffs + px->bytes) * (u32)*(u16 *)(qoffs + py->bytes);

            if (FUN_00430f00(*sum, term, sum)) {
                (*(u16 *)&product.bytes[roffs + 4])++;
            }
            poffs += 2;
            qoffs -= 2;
        }
        roffs += 2;
    }

    expsum -= 0x3ffe;
    while ((s16)expsum > 0 && !(product.ul.hi & 0x80000000)) {
        FUN_00430fa0(&product.ul.lo);
        expsum--;
    }
    if ((s16)expsum <= 0) {
        expsum--;
        while ((s16)expsum < 0) {
            if (product.words[0] & 1) {
                sticky++;
            }
            FUN_00430fe0(&product.ul.lo);
            expsum++;
        }
        if (sticky) {
            product.words[0] |= 1;
        }
    }

    if (product.words[0] > 0x8000) {
        if (product.parts.mant_lo == 0xffffffff) {
            product.parts.mant_lo = 0;
            if (product.parts.mant_hi == 0xffffffff) {
                product.parts.mant_hi = 0;
                if (product.parts.exponent == 0xffff) {
                    product.parts.exponent = 0x8000;
                    expsum++;
                } else {
                    product.parts.exponent++;
                }
            } else {
                product.parts.mant_hi++;
            }
        } else {
            product.parts.mant_lo++;
        }
    }

    if (expsum >= 0x7fff) {
        px->ul.med = 0;
        px->ul.lo = 0;
        px->ul.hi = sign ? 0xffff8000 : 0x7fff8000;
        return;
    }

    px->words[0] = product.words[1];
    px->parts.mant_lo = product.ul.med;
    px->parts.mant_hi = product.ul.hi;
    px->parts.exponent = (u16)(expsum | sign);
}
