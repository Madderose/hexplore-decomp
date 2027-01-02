#include <stdarg.h>
#include <string.h>
/* Unused here. MSVC 4.1 breaks cmp operand-order ties from the symbol table,
 * and only matches _input with this header context. */
#include <sys/types.h>
#include <time.h>
#include "hexplore_types.h"

typedef struct Fun0042c690Stream Fun0042c690Stream;

extern int DAT_004e6574;
extern u16 *DAT_004e6368;
extern char DAT_004e6578;
extern void (*DAT_004e61c0)(int, char *, char *);
extern char DAT_004e61dc[];
extern char DAT_004e61e4[];

// @sym __allmul 0x004301f0

extern int FUN_0042ea40(int ch, int mask);
extern int FUN_0042d3c0(int *counter, Fun0042c690Stream *stream);
extern void FUN_0042d3a0(int ch, Fun0042c690Stream *stream);
extern int FUN_00430340(int ch);
extern int FUN_0042d370(Fun0042c690Stream *stream);
extern int FUN_00430230(u16 *wide_out, const char *text, int count);
extern int FUN_0042d330(int ch);

#define CTYPE(c, mask) (DAT_004e6574 > 1 ? FUN_0042ea40((c), (mask)) : DAT_004e6368[(c)] & (mask))
#define IS_DIGIT(c) CTYPE(c, 4)
#define IS_SPACE(c) CTYPE(c, 8)
#define IS_XDIGIT(c) CTYPE(c, 0x80)
#define IS_LEADBYTE(c) (DAT_004e6368[(u8)(c)] & 0x8000)

#define INC() (++charcount, FUN_0042d370(stream))
#define UN_INC(c) (--charcount, FUN_0042d3a0((c), stream))
#define MUL10(x) ((((x) << 2) + (x)) << 1)
#define BUFFER_SIZE 349

// @hexplore 0x0042c690
// src: CRT_LIB input.obj::__input
int FUN_0042c690(Fun0042c690Stream *stream, const u8 *format, va_list arglist)
{
    char table[32];
    char floatstring[BUFFER_SIZE + 1];
    unsigned long number;
    void *pointer;
    void *start;
    char *scanptr;
    va_list arglistsave;
    __int64 num64;
    char reject;
    u16 wctemp;
    char temp[2];
    int ch;
    int charcount;
    int comchr;
    int count;
    int started;
    int width;
    int widthset;
    int integer64;
    char done_flag;
    char longone;
    char widechar;
    char negative;
    char suppress;
    char match;
    char fl_wchar_arg;
    u8 prevchar;
    u8 rngch;

    match = 0;
    charcount = 0;
    count = 0;

    while (*format) {
        if (IS_SPACE(*format)) {
            UN_INC(FUN_0042d3c0(&charcount, stream));
            while (FUN_00430340(*++format))
                ;
        }

        if (*format == '%') {
            number = 0;
            prevchar = 0;
            width = widthset = started = 0;
            fl_wchar_arg = done_flag = suppress = negative = reject = 0;
            widechar = 0;
            longone = 1;
            integer64 = 0;

            while (!done_flag) {
                comchr = *++format;
                if (IS_DIGIT((u8)comchr)) {
                    ++widthset;
                    width = MUL10(width);
                    width += comchr - '0';
                } else {
                    switch (comchr) {
                    case 'F':
                    case 'N':
                        break;
                    case 'h':
                        --longone;
                        --widechar;
                        break;
                    case 'I':
                        if (format[1] == '6' && format[2] == '4') {
                            format += 2;
                            ++integer64;
                            num64 = 0;
                            break;
                        }
                        goto default_label;
                    case 'L':
                        ++longone;
                        break;
                    case 'l':
                        ++longone;
                    case 'w':
                        ++widechar;
                        break;
                    case '*':
                        ++suppress;
                        break;
                    default:
                    default_label:
                        ++done_flag;
                        break;
                    }
                }
            }

            if (!suppress) {
                arglistsave = arglist;
                pointer = va_arg(arglist, void *);
            }
            done_flag = 0;

            if (!widechar) {
                if (*format == 'S' || *format == 'C') {
                    ++widechar;
                } else {
                    --widechar;
                }
            }

            comchr = (u8)(*format | 0x20);

            if (comchr != 'n') {
                if (comchr != 'c' && comchr != '{') {
                    ch = FUN_0042d3c0(&charcount, stream);
                } else {
                    ch = INC();
                }
            }

            if (widthset && width == 0) {
                goto error_return;
            }

            switch (comchr) {
            case 'c':
                if (!widthset) {
                    ++width;
                    ++widthset;
                }
                if (widechar > 0) {
                    fl_wchar_arg = 1;
                }
                scanptr = DAT_004e61e4;
                --reject;
                goto scan_set;

            case 's':
                if (widechar > 0) {
                    fl_wchar_arg = 1;
                }
                scanptr = DAT_004e61dc;
                --reject;
                goto scan_set;

            case '{':
                if (widechar > 0) {
                    fl_wchar_arg = 1;
                }
                scanptr = (char *)++format;
                if (*scanptr == '^') {
                    ++scanptr;
                    --reject;
                }

            scan_set:
                memset(table, 0, 32);
                if (comchr == '{' && *scanptr == ']') {
                    prevchar = ']';
                    ++scanptr;
                    table[']' >> 3] = 1 << (']' & 7);
                }

                while (*scanptr != ']') {
                    rngch = *scanptr++;
                    if (rngch != '-' || !prevchar || *scanptr == ']') {
                        prevchar = rngch;
                        table[rngch >> 3] |= 1 << (rngch & 7);
                    } else {
                        u8 last;

                        rngch = *scanptr++;
                        if (prevchar < rngch) {
                            last = rngch;
                        } else {
                            last = prevchar;
                            prevchar = rngch;
                        }
                        for (rngch = prevchar; last >= rngch; ++rngch) {
                            table[rngch >> 3] |= 1 << (rngch & 7);
                        }
                        prevchar = 0;
                    }
                }

                if (!*scanptr) {
                    goto finish;
                }
                if (comchr == '{') {
                    format = (const u8 *)scanptr;
                }

                start = pointer;
                UN_INC(ch);

                while (!widthset || width--) {
                    ch = INC();
                    if (ch != -1 && ((table[ch >> 3] ^ reject) & (1 << (ch & 7)))) {
                        if (!suppress) {
                            if (fl_wchar_arg) {
                                temp[0] = (char)ch;
                                if (IS_LEADBYTE(ch)) {
                                    temp[1] = (char)INC();
                                }
                                FUN_00430230(&wctemp, temp, DAT_004e6574);
                                *(u16 *)pointer = wctemp;
                                pointer = (u16 *)pointer + 1;
                            } else {
                                *(char *)pointer = (char)ch;
                                pointer = (char *)pointer + 1;
                            }
                        } else {
                            start = (char *)start + 1;
                        }
                    } else {
                        UN_INC(ch);
                        break;
                    }
                }

                if (start == pointer) {
                    goto finish;
                }
                if (!suppress) {
                    ++count;
                    if (comchr != 'c') {
                        if (fl_wchar_arg) {
                            *(u16 *)pointer = 0;
                        } else {
                            *(char *)pointer = 0;
                        }
                    }
                }
                break;

            case 'i':
                comchr = 'd';

            case 'x':
                if (ch == '-') {
                    negative = 1;
                    goto x_increment;
                } else if (ch == '+') {
                x_increment:
                    if (--width == 0 && widthset) {
                        done_flag = 1;
                    } else {
                        ch = INC();
                    }
                }

                if (ch == '0') {
                    ch = INC();
                    if ((char)ch == 'x' || (char)ch == 'X') {
                        ch = INC();
                        comchr = 'x';
                    } else {
                        started = 1;
                        if (comchr != 'x') {
                            comchr = 'o';
                        } else {
                            UN_INC(ch);
                            ch = '0';
                        }
                    }
                }
                goto get_number;

            case 'p':
                longone = 1;

            case 'o':
            case 'u':
            case 'd':
                if (ch == '-') {
                    negative = 1;
                    goto d_increment;
                } else if (ch == '+') {
                d_increment:
                    if (--width == 0 && widthset) {
                        done_flag = 1;
                    } else {
                        ch = INC();
                    }
                }

            get_number:
                if (integer64) {
                    while (!done_flag) {
                        if (comchr == 'x') {
                            if (IS_XDIGIT(ch)) {
                                num64 <<= 4;
                                ch = FUN_0042d330(ch);
                            } else {
                                ++done_flag;
                            }
                        } else if (IS_DIGIT(ch)) {
                            if (comchr == 'o') {
                                if (ch < '8') {
                                    num64 <<= 3;
                                } else {
                                    ++done_flag;
                                }
                            } else {
                                num64 = MUL10(num64);
                            }
                        } else {
                            ++done_flag;
                        }

                        if (!done_flag) {
                            ++started;
                            num64 += ch - '0';
                            if (widthset && !--width) {
                                ++done_flag;
                            } else {
                                ch = INC();
                            }
                        } else {
                            UN_INC(ch);
                        }
                    }
                    if (negative) {
                        num64 = -num64;
                    }
                } else {
                    while (!done_flag) {
                        if (comchr == 'x' || comchr == 'p') {
                            if (IS_XDIGIT(ch)) {
                                number <<= 4;
                                ch = FUN_0042d330(ch);
                            } else {
                                ++done_flag;
                            }
                        } else if (IS_DIGIT(ch)) {
                            if (comchr == 'o') {
                                if (ch < '8') {
                                    number <<= 3;
                                } else {
                                    ++done_flag;
                                }
                            } else {
                                number = MUL10(number);
                            }
                        } else {
                            ++done_flag;
                        }

                        if (!done_flag) {
                            ++started;
                            number += ch - '0';
                            if (widthset && !--width) {
                                ++done_flag;
                            } else {
                                ch = INC();
                            }
                        } else {
                            UN_INC(ch);
                        }
                    }
                    if (negative) {
                        number = (unsigned long)(-(long)number);
                    }
                }

                if (comchr == 'F') {
                    started = 0;
                }
                if (!started) {
                    goto finish;
                }
                if (!suppress) {
                    ++count;
                assign_number:
                    if (integer64) {
                        *(__int64 *)pointer = num64;
                    } else if (longone) {
                        *(long *)pointer = number;
                    } else {
                        *(short *)pointer = (short)number;
                    }
                }
                break;

            case 'n':
                number = charcount;
                if (!suppress) {
                    goto assign_number;
                }
                break;

            case 'e':
            case 'f':
            case 'g':
                scanptr = floatstring;
                if (ch == '-') {
                    *scanptr++ = '-';
                    goto f_increment;
                } else if (ch == '+') {
                f_increment:
                    --width;
                    ch = INC();
                }

                if (!widthset || width > BUFFER_SIZE) {
                    width = BUFFER_SIZE;
                }

                while (IS_DIGIT(ch) && width--) {
                    *scanptr++ = (char)ch;
                    ++started;
                    ch = INC();
                }

                if ((char)ch == DAT_004e6578 && width--) {
                    ch = INC();
                    *scanptr++ = DAT_004e6578;
                    while (IS_DIGIT(ch) && width--) {
                        *scanptr++ = (char)ch;
                        ++started;
                        ch = INC();
                    }
                }

                if (started && (ch == 'e' || ch == 'E') && width--) {
                    *scanptr++ = 'e';
                    ch = INC();

                    if (ch == '-') {
                        *scanptr++ = '-';
                        goto f_increment2;
                    } else if (ch == '+') {
                    f_increment2:
                        if (!width--) {
                            ++width;
                        } else {
                            ch = INC();
                        }
                    }

                    while (IS_DIGIT(ch) && width--) {
                        *scanptr++ = (char)ch;
                        ++started;
                        ch = INC();
                    }
                }

                UN_INC(ch);

                if (!started) {
                    goto finish;
                }
                if (!suppress) {
                    ++count;
                    *scanptr = '\0';
                    DAT_004e61c0(longone - 1, (char *)pointer, floatstring);
                }
                break;

            default:
                if ((int)*format != ch) {
                    goto error_return;
                }
                --match;
                if (!suppress) {
                    arglist = arglistsave;
                }
            }

            ++match;
            ++format;
        } else {
            if ((int)*format++ != (ch = INC())) {
                goto error_return;
            }
            if (IS_LEADBYTE(ch)) {
                int second;

                if ((int)*format++ != (second = INC())) {
                    UN_INC(second);
                    goto error_return;
                }
                --charcount;
            }
        }

        if (ch == -1 && (*format != '%' || format[1] != 'n')) {
            break;
        }
    }
    goto finish;

error_return:
    UN_INC(ch);

finish:
    if (ch == -1) {
        return (count || match) ? count : -1;
    }
    return count;
}
