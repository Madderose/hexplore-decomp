#include <limits.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hexplore_types.h"

/* Formatted output core of the C runtime (printf family). */

#define BUFFERSIZE 512

#define FL_SIGN 0x0001
#define FL_SIGNSP 0x0002
#define FL_LEFT 0x0004
#define FL_LEADZERO 0x0008
#define FL_LONG 0x0010
#define FL_SHORT 0x0020
#define FL_SIGNED 0x0040
#define FL_ALTERNATE 0x0080
#define FL_NEGATIVE 0x0100
#define FL_FORCEOCTAL 0x0200
#define FL_WIDECHAR 0x0800
#define FL_I64 0x8000

#define CT_LEADBYTE 0x8000

enum {
    ST_NORMAL,
    ST_PERCENT,
    ST_FLAG,
    ST_WIDTH,
    ST_DOT,
    ST_PRECIS,
    ST_SIZE,
    ST_TYPE
};

typedef struct Fun0042d540CountedString {
    s16 length;
    s16 maximum_length;
    char* buffer;
} Fun0042d540CountedString;

typedef struct Fun0042d540Double {
    double value;
} Fun0042d540Double;

// @sym __aullrem 0x004309a0
// @sym __aulldiv 0x00430930

extern const char DAT_0043e210[];
extern char* DAT_004e61e8;
extern u16* DAT_004e61ec;
extern u16* DAT_004e6368;

extern void (*DAT_004e61b8)(double* value, char* text, int format, int precision, int capitals);
extern void (*DAT_004e61bc)(char* text);
extern void (*DAT_004e61c4)(char* text);

extern void FUN_0042df20(int ch, FILE* stream, int* written_count);
extern void FUN_0042df70(int ch, int count, FILE* stream, int* written_count);
extern void FUN_0042dfb0(const char* text, int count, FILE* stream, int* written_count);
extern int FUN_0042dff0(va_list* cursor);
extern __int64 FUN_0042e000(va_list* cursor);
extern u16 FUN_0042e020(va_list* cursor);
extern int FUN_00430890(char* dest, u16 wide_char);

// @hexplore 0x0042d540
// src: CRT_LIB output.obj::__output
int crt_output(FILE* stream, const char* format, va_list arguments)
{
    int hexadd;
    char ch;
    int flags;
    int state;
    int char_class;
    int radix;
    int written;
    int field_width;
    int precision;
    char prefix[2];
    int text_length;
    int prefix_length;
    int capitals;
    int no_output;
    union {
        char* narrow;
        u16* wide;
    } text;
    char buffer[BUFFERSIZE];
    u16 wide_char;
    int buffer_is_wide;
    int padding;

    written = 0;
    state = ST_NORMAL;

    while ((ch = *format++) != '\0' && written >= 0) {
        char_class = (ch < ' ' || ch > 'x') ? 0 : DAT_0043e210[ch - ' '] & 0xf;
        state = DAT_0043e210[char_class * 8 + state] >> 4;

        switch (state) {
        case ST_NORMAL:
        NORMAL_STATE:
            buffer_is_wide = 0;
            if (DAT_004e6368[(u8)ch] & CT_LEADBYTE) {
                FUN_0042df20(ch, stream, &written);
                ch = *format++;
            }
            FUN_0042df20(ch, stream, &written);
            break;

        case ST_PERCENT:
            prefix_length = field_width = no_output = capitals = 0;
            precision = -1;
            flags = 0;
            buffer_is_wide = 0;
            break;

        case ST_FLAG:
            switch (ch) {
            case ' ':
                flags |= FL_SIGNSP;
                break;
            case '#':
                flags |= FL_ALTERNATE;
                break;
            case '+':
                flags |= FL_SIGN;
                break;
            case '-':
                flags |= FL_LEFT;
                break;
            case '0':
                flags |= FL_LEADZERO;
                break;
            }
            break;

        case ST_WIDTH:
            if (ch == '*') {
                field_width = FUN_0042dff0(&arguments);
                if (field_width < 0) {
                    flags |= FL_LEFT;
                    field_width = -field_width;
                }
            } else {
                field_width = field_width * 10 + (ch - '0');
            }
            break;

        case ST_DOT:
            precision = 0;
            break;

        case ST_PRECIS:
            if (ch == '*') {
                precision = FUN_0042dff0(&arguments);
                if (precision < 0) {
                    precision = -1;
                }
            } else {
                precision = precision * 10 + (ch - '0');
            }
            break;

        case ST_SIZE:
            switch (ch) {
            case 'l':
                flags |= FL_LONG;
                break;
            case 'I':
                if (*format == '6' && *(format + 1) == '4') {
                    format += 2;
                    flags |= FL_I64;
                } else {
                    state = ST_NORMAL;
                    goto NORMAL_STATE;
                }
                break;
            case 'h':
                flags |= FL_SHORT;
                break;
            case 'w':
                flags |= FL_WIDECHAR;
                break;
            }
            break;

        case ST_TYPE:
            switch (ch) {
            case 'C':
                if (!(flags & (FL_SHORT | FL_LONG | FL_WIDECHAR))) {
                    flags |= FL_WIDECHAR;
                }
            case 'c':
                if (flags & (FL_LONG | FL_WIDECHAR)) {
                    wide_char = FUN_0042e020(&arguments);
                    text_length = FUN_00430890(buffer, wide_char);
                    if (text_length < 0) {
                        no_output = 1;
                    }
                } else {
                    u16 narrow_char;

                    narrow_char = (u16)FUN_0042dff0(&arguments);
                    buffer[0] = (char)narrow_char;
                    text_length = 1;
                }
                text.narrow = buffer;
                break;

            case 'Z': {
                Fun0042d540CountedString* counted;

                counted = (Fun0042d540CountedString*)FUN_0042dff0(&arguments);
                if (counted == NULL || counted->buffer == NULL) {
                    text.narrow = DAT_004e61e8;
                    text_length = strlen(text.narrow);
                } else if (flags & FL_WIDECHAR) {
                    text.wide = (u16*)counted->buffer;
                    text_length = counted->length / sizeof(u16);
                    buffer_is_wide = 1;
                } else {
                    buffer_is_wide = 0;
                    text.narrow = counted->buffer;
                    text_length = counted->length;
                }
                break;
            }

            case 'S':
                if (!(flags & (FL_SHORT | FL_LONG | FL_WIDECHAR))) {
                    flags |= FL_WIDECHAR;
                }
            case 's': {
                int limit;
                char* end;
                u16* wide_end;

                limit = (precision == -1) ? INT_MAX : precision;
                text.narrow = (char*)FUN_0042dff0(&arguments);
                if (flags & (FL_LONG | FL_WIDECHAR)) {
                    if (text.wide == NULL) {
                        text.wide = DAT_004e61ec;
                    }
                    buffer_is_wide = 1;
                    wide_end = text.wide;
                    for (text_length = 0; limit > text_length && *wide_end; wide_end++) {
                        char mb[MB_LEN_MAX];
                        int count;

                        count = FUN_00430890(mb, *wide_end);
                        if (count == 0) {
                            break;
                        }
                        text_length += count;
                    }
                } else {
                    if (text.narrow == NULL) {
                        text.narrow = DAT_004e61e8;
                    }
                    end = text.narrow;
                    while (limit-- && *end) {
                        ++end;
                    }
                    text_length = end - text.narrow;
                }
                break;
            }

            case 'n': {
                int* result;

                result = (int*)FUN_0042dff0(&arguments);
                if (flags & FL_SHORT) {
                    *(s16*)result = (s16)written;
                } else {
                    *result = written;
                }
                no_output = 1;
                break;
            }

            case 'E':
            case 'G':
                capitals = 1;
                ch += 'a' - 'A';
            case 'e':
            case 'f':
            case 'g': {
                Fun0042d540Double argument;

                flags |= FL_SIGNED;
                text.narrow = buffer;
                if (precision < 0) {
                    precision = 6;
                } else if (precision == 0 && ch == 'g') {
                    precision = 1;
                }
                argument = va_arg(arguments, Fun0042d540Double);
                (*DAT_004e61b8)(&argument.value, text.narrow, ch, precision, capitals);
                if ((flags & FL_ALTERNATE) && precision == 0) {
                    (*DAT_004e61c4)(text.narrow);
                }
                if (ch == 'g' && !(flags & FL_ALTERNATE)) {
                    (*DAT_004e61bc)(text.narrow);
                }
                if (*text.narrow == '-') {
                    flags |= FL_NEGATIVE;
                    ++text.narrow;
                }
                text_length = strlen(text.narrow);
                break;
            }

            case 'd':
            case 'i':
                flags |= FL_SIGNED;
                radix = 10;
                goto COMMON_INT;

            case 'u':
                radix = 10;
                goto COMMON_INT;

            case 'p':
                precision = 2 * sizeof(void*);
            case 'X':
                hexadd = 'A' - '9' - 1;
                goto COMMON_HEX;

            case 'x':
                hexadd = 'a' - '9' - 1;
            COMMON_HEX:
                radix = 16;
                if (flags & FL_ALTERNATE) {
                    prefix[0] = '0';
                    prefix[1] = (char)('x' - 'a' + '9' + 1 + hexadd);
                    prefix_length = 2;
                }
                goto COMMON_INT;

            case 'o':
                radix = 8;
                if (flags & FL_ALTERNATE) {
                    flags |= FL_FORCEOCTAL;
                }

            COMMON_INT: {
                unsigned __int64 number;
                int digit;
                __int64 value;

                if (flags & FL_I64) {
                    value = FUN_0042e000(&arguments);
                } else if (flags & FL_SHORT) {
                    if (flags & FL_SIGNED) {
                        value = (s16)FUN_0042dff0(&arguments);
                    } else {
                        value = (u16)FUN_0042dff0(&arguments);
                    }
                } else {
                    if (flags & FL_SIGNED) {
                        value = FUN_0042dff0(&arguments);
                    } else {
                        value = (unsigned long)FUN_0042dff0(&arguments);
                    }
                }

                if ((flags & FL_SIGNED) && value < 0) {
                    number = -value;
                    flags |= FL_NEGATIVE;
                } else {
                    number = value;
                }

                if ((flags & FL_I64) == 0) {
                    number &= 0xffffffff;
                }

                if (precision < 0) {
                    precision = 1;
                } else {
                    flags &= ~FL_LEADZERO;
                }

                if (number == 0) {
                    prefix_length = 0;
                }

                text.narrow = &buffer[BUFFERSIZE - 1];
                while (precision-- > 0 || number != 0) {
                    digit = (int)(number % radix) + '0';
                    number /= radix;
                    if (digit > '9') {
                        digit += hexadd;
                    }
                    *text.narrow-- = (char)digit;
                }

                text_length = &buffer[BUFFERSIZE - 1] - text.narrow;
                ++text.narrow;

                if ((flags & FL_FORCEOCTAL) && (*text.narrow != '0' || text_length == 0)) {
                    *--text.narrow = '0';
                    ++text_length;
                }
                break;
            }
            }

            if (!no_output) {
                if (flags & FL_SIGNED) {
                    if (flags & FL_NEGATIVE) {
                        prefix[0] = '-';
                        prefix_length = 1;
                    } else if (flags & FL_SIGN) {
                        prefix[0] = '+';
                        prefix_length = 1;
                    } else if (flags & FL_SIGNSP) {
                        prefix[0] = ' ';
                        prefix_length = 1;
                    }
                }

                padding = field_width - text_length - prefix_length;

                if (!(flags & (FL_LEFT | FL_LEADZERO))) {
                    FUN_0042df70(' ', padding, stream, &written);
                }

                FUN_0042dfb0(prefix, prefix_length, stream, &written);

                if ((flags & FL_LEADZERO) && !(flags & FL_LEFT)) {
                    FUN_0042df70('0', padding, stream, &written);
                }

                if (buffer_is_wide && text_length > 0) {
                    u16* source;
                    int remaining;

                    source = text.wide;
                    remaining = text_length;
                    while (remaining--) {
                        char mb[MB_LEN_MAX + 1];
                        int count;

                        count = FUN_00430890(mb, *source++);
                        if (count <= 0) {
                            break;
                        }
                        FUN_0042dfb0(mb, count, stream, &written);
                    }
                } else {
                    FUN_0042dfb0(text.narrow, text_length, stream, &written);
                }

                if (flags & FL_LEFT) {
                    FUN_0042df70(' ', padding, stream, &written);
                }
            }
            break;
        }
    }

    return written;
}
