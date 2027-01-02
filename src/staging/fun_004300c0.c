#include "hexplore_types.h"

struct Fun004300c0Extended {
    u8 bytes[10];
};

struct Fun004300c0Digits {
    s16 exponent;
    s8 sign;
    u8 length;
    char mantissa[24];
};

struct Fun004300c0Result {
    s32 sign;
    s32 decimal_point;
    s32 flag;
    char* mantissa;
};

extern struct Fun004300c0Digits DAT_004eb710;
extern struct Fun004300c0Result DAT_004eb730;

void FUN_00430130(struct Fun004300c0Extended* extended, double* value);
s32 FUN_00431860(struct Fun004300c0Extended extended, s32 digit_count, s32 mode,
                 struct Fun004300c0Digits* digits);

// @hexplore 0x004300c0
// src: CRT_LIB cfout.obj::__fltout
struct Fun004300c0Result* crt_fltout(double value)
{
    struct Fun004300c0Extended extended;

    FUN_00430130(&extended, &value);
    DAT_004eb730.flag = FUN_00431860(extended, 17, 0, &DAT_004eb710);
    DAT_004eb730.sign = DAT_004eb710.sign;
    DAT_004eb730.decimal_point = DAT_004eb710.exponent;
    DAT_004eb730.mantissa = DAT_004eb710.mantissa;
    return &DAT_004eb730;
}
