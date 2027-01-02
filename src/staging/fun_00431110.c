#include "hexplore_types.h"

/* 12-byte long double image: guard word, 64-bit mantissa, sign/exponent. */
#pragma pack(push, 2)
typedef struct Fun00431110Ld12 {
    u16 guard;
    u32 mantissa_low;
    u32 mantissa_high;
    u16 sign_exponent;
} Fun00431110Ld12;
#pragma pack(pop)

extern s32 DAT_004e6574; /* multibyte character width */
extern u16 *DAT_004e6368; /* character class table */
extern char DAT_004e6578[]; /* decimal point */

extern s32 FUN_0042ea40(s32 ch, s32 mask);
extern void FUN_00431020(char *digits, u32 digit_count, Fun00431110Ld12 *value);
extern void FUN_004320f0(Fun00431110Ld12 *value, s32 power, s32 keep_guard);

#define IS_DIGIT(ch)                                                                         \
    (DAT_004e6574 > 1 ? FUN_0042ea40((s32)(u8)(ch), 4) : DAT_004e6368[(u8)(ch)] & 4)
#define IS_NONZERO_DIGIT(ch) ((ch) >= '1' && (ch) <= '9')

#define MAX_DIGITS 24
#define MAX_SCALE 5200

enum {
    STATE_INIT,
    STATE_LEADING_ZEROS,
    STATE_MANTISSA_SIGN,
    STATE_INTEGER,
    STATE_FRACTION,
    STATE_POINT,
    STATE_EXPONENT,
    STATE_EXPONENT_SIGN,
    STATE_EXPONENT_ZEROS,
    STATE_EXPONENT_DIGITS,
    STATE_END,
    STATE_IMPLICIT_EXPONENT
};

/* Parses a decimal string into a 12-byte long double (same shape as CRT __strgtold12). */
// @hexplore 0x00431110
// src: CRT_LIB strgtold.obj::___strgtold12
u32 crt_strgtold12(Fun00431110Ld12 *result, const char **end_ptr, const char *str, s32 keep_guard,
                 s32 scale, s32 implied_point, s32 implicit_exponent)
{
    char digits[MAX_DIGITS + 1];
    char *digit_ptr = digits;
    u16 mantissa_sign = 0;
    s32 exponent_sign = 1;
    u32 digit_count = 0;
    s32 found_digit = 0;
    s32 found_point = 0;
    s32 found_exponent = 0;
    s32 overflow = 0;
    s32 underflow = 0;
    s32 power = 0;
    s32 exponent_adjust = 0;
    u32 flags = 0;
    s32 state = STATE_INIT;
    char c;
    const char *p;
    const char *saved;
    Fun00431110Ld12 value;
    u32 low;
    u32 high;
    u16 guard;
    u16 exponent;

    for (saved = p = str; *p == ' ' || *p == '\t' || *p == '\n' || *p == '\r'; p++) {
    }

    while (state != STATE_END) {
        c = *p++;
        switch (state) {
        case STATE_INIT:
            if (IS_NONZERO_DIGIT(c)) {
                state = STATE_INTEGER;
                p--;
            } else if (c == *DAT_004e6578) {
                state = STATE_POINT;
            } else {
                switch (c) {
                case '+':
                    mantissa_sign = 0;
                    state = STATE_MANTISSA_SIGN;
                    break;
                case '-':
                    mantissa_sign = 0x8000;
                    state = STATE_MANTISSA_SIGN;
                    break;
                case '0':
                    state = STATE_LEADING_ZEROS;
                    break;
                default:
                    state = STATE_END;
                    p--;
                    break;
                }
            }
            break;

        case STATE_LEADING_ZEROS:
            found_digit = 1;
            if (IS_NONZERO_DIGIT(c)) {
                state = STATE_INTEGER;
                p--;
            } else if (c == *DAT_004e6578) {
                state = STATE_FRACTION;
            } else {
                switch (c) {
                case '+':
                case '-':
                    p--;
                    state = STATE_IMPLICIT_EXPONENT;
                    break;
                case '0':
                    state = STATE_LEADING_ZEROS;
                    break;
                case 'D':
                case 'E':
                case 'd':
                case 'e':
                    state = STATE_EXPONENT;
                    break;
                default:
                    state = STATE_END;
                    p--;
                    break;
                }
            }
            break;

        case STATE_MANTISSA_SIGN:
            if (IS_NONZERO_DIGIT(c)) {
                state = STATE_INTEGER;
                p--;
            } else if (c == *DAT_004e6578) {
                state = STATE_POINT;
            } else {
                switch (c) {
                case '0':
                    state = STATE_LEADING_ZEROS;
                    break;
                default:
                    state = STATE_END;
                    p = saved;
                    break;
                }
            }
            break;

        case STATE_INTEGER:
            found_digit = 1;
            while (IS_DIGIT(c)) {
                if (digit_count < MAX_DIGITS + 1) {
                    digit_count++;
                    *digit_ptr++ = c - '0';
                } else {
                    exponent_adjust++;
                }
                c = *p++;
            }
            if (c == *DAT_004e6578) {
                state = STATE_FRACTION;
            } else {
                switch (c) {
                case '+':
                case '-':
                    p--;
                    state = STATE_IMPLICIT_EXPONENT;
                    break;
                case 'D':
                case 'E':
                case 'd':
                case 'e':
                    state = STATE_EXPONENT;
                    break;
                default:
                    state = STATE_END;
                    p--;
                    break;
                }
            }
            break;

        case STATE_FRACTION:
            found_digit = 1;
            found_point = 1;
            if (digit_count == 0) {
                while (c == '0') {
                    c = *p++;
                    exponent_adjust--;
                }
            }
            while (IS_DIGIT(c)) {
                if (digit_count < MAX_DIGITS + 1) {
                    digit_count++;
                    *digit_ptr++ = c - '0';
                    exponent_adjust--;
                }
                c = *p++;
            }
            switch (c) {
            case '+':
            case '-':
                p--;
                state = STATE_IMPLICIT_EXPONENT;
                break;
            case 'D':
            case 'E':
            case 'd':
            case 'e':
                state = STATE_EXPONENT;
                break;
            default:
                state = STATE_END;
                p--;
                break;
            }
            break;

        case STATE_POINT:
            found_point = 1;
            if (IS_DIGIT(c)) {
                state = STATE_FRACTION;
                p--;
            } else {
                state = STATE_END;
                p = saved;
            }
            break;

        case STATE_EXPONENT:
            saved = p - 2;
            if (IS_NONZERO_DIGIT(c)) {
                state = STATE_EXPONENT_DIGITS;
                p--;
            } else {
                switch (c) {
                case '+':
                    state = STATE_EXPONENT_SIGN;
                    break;
                case '-':
                    exponent_sign = -1;
                    state = STATE_EXPONENT_SIGN;
                    break;
                case '0':
                    state = STATE_EXPONENT_ZEROS;
                    break;
                default:
                    state = STATE_END;
                    p = saved;
                    break;
                }
            }
            break;

        case STATE_EXPONENT_SIGN:
            if (IS_NONZERO_DIGIT(c)) {
                state = STATE_EXPONENT_DIGITS;
                p--;
            } else {
                switch (c) {
                case '0':
                    state = STATE_EXPONENT_ZEROS;
                    break;
                default:
                    state = STATE_END;
                    p = saved;
                    break;
                }
            }
            break;

        case STATE_EXPONENT_ZEROS:
            found_exponent = 1;
            while (c == '0') {
                c = *p++;
            }
            if (IS_NONZERO_DIGIT(c)) {
                state = STATE_EXPONENT_DIGITS;
                p--;
            } else {
                state = STATE_END;
                p--;
            }
            break;

        case STATE_EXPONENT_DIGITS: {
            s32 long_power = 0;

            found_exponent = 1;
            while (IS_DIGIT(c)) {
                long_power = long_power * 10 + c - '0';
                if (long_power > MAX_SCALE) {
                    long_power = MAX_SCALE + 1;
                    break;
                }
                c = *p++;
            }
            power = long_power;
            while (IS_DIGIT(c)) {
                c = *p++;
            }
            state = STATE_END;
            p--;
            break;
        }

        case STATE_IMPLICIT_EXPONENT:
            if (implicit_exponent) {
                saved = p - 1;
                switch (c) {
                case '+':
                    state = STATE_EXPONENT_SIGN;
                    break;
                case '-':
                    exponent_sign = -1;
                    state = STATE_EXPONENT_SIGN;
                    break;
                default:
                    state = STATE_END;
                    p = saved;
                    break;
                }
            } else {
                state = STATE_END;
                p--;
            }
            break;
        }
    }

    *end_ptr = p;

    if (found_digit) {
        if (digit_count > MAX_DIGITS) {
            if (digits[MAX_DIGITS - 1] >= 5) {
                digits[MAX_DIGITS - 1]++;
            }
            digit_ptr--;
            exponent_adjust++;
            digit_count = MAX_DIGITS;
        }
        if (digit_count > 0) {
            for (digit_ptr--; *digit_ptr == 0; digit_ptr--) {
                digit_count--;
                exponent_adjust++;
            }
            FUN_00431020(digits, digit_count, &value);
            if (exponent_sign < 0) {
                power = -power;
            }
            power += exponent_adjust;
            if (!found_exponent) {
                power += scale;
            }
            if (!found_point) {
                power -= implied_point;
            }
            if (power > MAX_SCALE) {
                overflow = 1;
            } else if (power < -MAX_SCALE) {
                underflow = 1;
            } else {
                FUN_004320f0(&value, power, keep_guard);
                guard = value.guard;
                low = value.mantissa_low;
                exponent = value.sign_exponent;
                high = value.mantissa_high;
            }
        } else {
            guard = 0;
            high = 0;
            exponent = 0;
            low = 0;
        }
    }

    if (!found_digit) {
        guard = 0;
        high = 0;
        exponent = 0;
        low = 0;
        flags = 4;
    } else if (overflow) {
        exponent = 0x7fff;
        high = 0x80000000;
        guard = 0;
        low = 0;
        flags = 2;
    } else if (underflow) {
        guard = 0;
        high = 0;
        exponent = 0;
        low = 0;
        flags = 1;
    }

    result->guard = guard;
    result->mantissa_low = low;
    result->sign_exponent = exponent | mantissa_sign;
    result->mantissa_high = high;
    return flags;
}
