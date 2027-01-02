#include "hexplore_types.h"

/* 12-byte long double image: guard word, 64-bit mantissa, sign/exponent. */
#pragma pack(push, 2)
typedef struct Fun004320f0Ld12 {
    u16 guard;
    u32 mantissa_low;
    u32 mantissa_high;
    u16 sign_exponent;
} Fun004320f0Ld12;
#pragma pack(pop)

extern Fun004320f0Ld12 DAT_004e6b68[];
extern Fun004320f0Ld12 DAT_004e6cc8[];
extern void FUN_00431e40(Fun004320f0Ld12 *value, Fun004320f0Ld12 *factor);

/* Scales a 12-byte value by a power of ten (same shape as CRT __multtenpow12). */
// @hexplore 0x004320f0
// src: CRT_LIB tenpow.obj::___multtenpow12
void crt_multtenpow12(Fun004320f0Ld12 *value, s32 power, s32 keep_guard)
{
    s32 digit;
    Fun004320f0Ld12 *factor;
    Fun004320f0Ld12 adjusted;
    Fun004320f0Ld12 *table = DAT_004e6b68;
    s32 remaining = power;

    if (remaining != 0) {
        if (remaining < 0) {
            remaining = -remaining;
            table = DAT_004e6cc8;
        }
        if (keep_guard == 0) {
            value->guard = 0;
        }
        while (remaining != 0) {
            table += 7;
            digit = remaining & 7;
            remaining >>= 3;
            if (digit != 0) {
                factor = table + digit;
                if (factor->guard >= 0x8000) {
                    adjusted = *factor;
                    factor = &adjusted;
                    adjusted.mantissa_low--;
                }
                FUN_00431e40(value, factor);
            }
        }
    }
}
