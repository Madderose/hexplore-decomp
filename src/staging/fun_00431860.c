#include <string.h>

#include "hexplore_types.h"

#pragma pack(2)
struct Fun00431860Ld12 {
    u16 extra;
    u32 man_lo;
    u32 man_hi;
    union {
        u16 exponent;
        u8 bytes[2];
    } top;
};

#pragma pack()

#pragma pack(2)
union Fun00431860Long {
    u8 bytes[10];
    struct {
        u32 man_lo;
        u32 man_hi;
        u16 sign_exponent;
    } fields;
};
#pragma pack()

struct Fun00431860Fos {
    s16 exponent;
    char sign;
    char length;
    char digits[22];
};

struct Fun00431860Bytes {
    u8 bytes[12];
};

extern void FUN_004320f0(struct Fun00431860Ld12* value, s32 power, u32 flags);
extern void FUN_00431e40(struct Fun00431860Ld12* value, struct Fun00431860Bytes* factor);
extern void FUN_00430fa0(struct Fun00431860Ld12* value);
extern void FUN_00430fe0(struct Fun00431860Ld12* value);
extern void FUN_00430f30(struct Fun00431860Ld12* value, struct Fun00431860Ld12* addend);

// @hexplore 0x00431860
// src: CRT_LIB x10fout.obj::$I10_OUTPUT
s32 FUN_00431860(union Fun00431860Long value, s32 digit_count, u32 flags,
                 struct Fun00431860Fos* out)
{
    struct Fun00431860Bytes one_tenth = {
        { 0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xfb, 0x3f }
    };
    struct Fun00431860Ld12 work;
    struct Fun00431860Ld12 saved;
    u16 exponent;
    u16 sign;
    u16 high;
    u16 low;
    s16 power;
    char* first;
    char* cursor;
    s32 i;
    s32 result = 1;
    s32 binary_exponent;

    sign = (u16)(value.fields.sign_exponent & 0x8000);
    exponent = (u16)(value.fields.sign_exponent & 0x7fff);
    if (sign) {
        out->sign = '-';
    } else {
        out->sign = ' ';
    }

    if (exponent == 0 && value.fields.man_hi == 0 && value.fields.man_lo == 0) {
        out->sign = ' ';
        out->exponent = 0;
        out->length = 1;
        out->digits[0] = '0';
        out->digits[1] = 0;
        return 1;
    }

    if (exponent == 0x7fff) {
        out->exponent = 1;
        if (!(value.fields.man_hi == 0x80000000 && value.fields.man_lo == 0) && !(value.fields.man_hi & 0x40000000)) {
            strcpy(out->digits, "1#SNAN");
            out->length = 6;
            result = 0;
        } else if (sign && value.fields.man_hi == 0xc0000000 && value.fields.man_lo == 0) {
            strcpy(out->digits, "1#IND");
            out->length = 5;
            result = 0;
        } else if (value.fields.man_hi == 0x80000000 && value.fields.man_lo == 0) {
            strcpy(out->digits, "1#INF");
            out->length = 5;
            result = 0;
        } else {
            strcpy(out->digits, "1#QNAN");
            out->length = 6;
            result = 0;
        }
    } else {
        high = (u16)(exponent >> 8);
        low = (u16)(value.fields.man_hi >> 24);
        power = (s16)((s32)(0x4d10 * (u32)exponent + 0x4d * (u32)(high + low * 2) - 0x134312f4) >> 16);
        work.top.exponent = exponent;
        work.man_hi = value.fields.man_hi;
        work.man_lo = value.fields.man_lo;
        work.extra = 0;
        FUN_004320f0(&work, -power, 1);
        if (work.top.exponent >= 0x3fff) {
            power++;
            FUN_00431e40(&work, &one_tenth);
        }
        out->exponent = power;
        if (flags & 1) {
            if ((digit_count += power) <= 0) {
                out->sign = ' ';
                out->exponent = 0;
                out->length = 1;
                out->digits[0] = '0';
                out->digits[1] = 0;
                return 1;
            }
        }
        if (digit_count > 21) {
            digit_count = 21;
        }
        binary_exponent = work.top.exponent - 0x3ffe;
        work.top.exponent = 0;
        for (i = 0; i < 8; i++) {
            FUN_00430fa0(&work);
        }
        if (binary_exponent < 0) {
            for (i = (-binary_exponent) & 0xff; i > 0; i--) {
                FUN_00430fe0(&work);
            }
        }
        first = out->digits;
        cursor = first;
        for (i = digit_count + 1; i > 0; i--) {
            saved = work;
            FUN_00430fa0(&work);
            FUN_00430fa0(&work);
            FUN_00430f30(&work, &saved);
            FUN_00430fa0(&work);
            *cursor++ = (char)(work.top.bytes[1] + '0');
            work.top.bytes[1] = 0;
        }
        i = *--cursor;
        cursor--;
        if ((char)i >= '5') {
            while (cursor >= first && *cursor == '9') {
                *cursor-- = '0';
            }
            if (cursor < first) {
                out->exponent++;
                cursor++;
            }
            (*cursor)++;
        } else {
            while (cursor >= first && *cursor == '0') {
                cursor--;
            }
            if (cursor < first) {
                out->exponent = 0;
                out->sign = ' ';
                out->length = 1;
                out->digits[0] = '0';
                out->digits[1] = 0;
                return 1;
            }
        }
        out->length = (char)(cursor - (char*)out - 3);
        out->digits[out->length] = 0;
    }
    return result;
}
