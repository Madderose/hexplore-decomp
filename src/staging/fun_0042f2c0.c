#include "hexplore_types.h"

/* multibyte lead-byte table, indexed by character value */
extern u8 DAT_004e6589[];

#define IS_LEAD_BYTE(ch) (DAT_004e6589[(u8)(ch)] & 4)

/* Splits a command line into program name and arguments (CRT argv parser). */
// @hexplore 0x0042f2c0
// src: CRT_LIB stdargv.obj::_parse_cmdline
void crt_parse_cmdline(char* cmdstart, char** argv, char* args, s32* numargs, s32* numchars)
{
    char* p;
    u8 c;
    s32 inquote;
    s32 copychar;
    u32 numslash;

    *numchars = 0;
    *numargs = 1;

    p = cmdstart;
    if (argv)
        *argv++ = args;

    if (*p == '\"') {
        while (*(++p) != '\"' && *p != '\0') {
            if (IS_LEAD_BYTE(*p)) {
                ++*numchars;
                if (args)
                    *args++ = *p++;
            }
            ++*numchars;
            if (args)
                *args++ = *p;
        }
        ++*numchars;
        if (args)
            *args++ = '\0';
        if (*p == '\"')
            p++;
    } else {
        do {
            ++*numchars;
            if (args)
                *args++ = *p;
            c = (u8)*p++;
            if (IS_LEAD_BYTE(c)) {
                ++*numchars;
                if (args)
                    *args++ = *p;
                p++;
            }
        } while (c != ' ' && c != '\0' && c != '\t');

        if (c == '\0') {
            p--;
        } else {
            if (args)
                *(args - 1) = '\0';
        }
    }

    inquote = 0;

    for (;;) {
        if (*p) {
            while (*p == ' ' || *p == '\t')
                ++p;
        }
        if (*p == '\0')
            break;

        if (argv)
            *argv++ = args;
        ++*numargs;

        for (;;) {
            copychar = 1;
            numslash = 0;
            while (*p == '\\') {
                ++p;
                ++numslash;
            }
            if (*p == '\"') {
                if (numslash % 2 == 0) {
                    if (inquote) {
                        if (p[1] == '\"')
                            p++;
                        else
                            copychar = 0;
                    } else {
                        copychar = 0;
                    }
                    inquote = !inquote;
                }
                numslash /= 2;
            }

            while (numslash--) {
                if (args)
                    *args++ = '\\';
                ++*numchars;
            }

            if (*p == '\0' || (!inquote && (*p == ' ' || *p == '\t')))
                break;

            if (copychar) {
                if (args) {
                    if (IS_LEAD_BYTE(*p)) {
                        *args++ = *p++;
                        ++*numchars;
                    }
                    *args++ = *p;
                } else {
                    if (IS_LEAD_BYTE(*p)) {
                        ++p;
                        ++*numchars;
                    }
                }
                ++*numchars;
            }
            ++p;
        }

        if (args)
            *args++ = '\0';
        ++*numchars;
    }

    if (argv)
        *argv++ = 0;
    ++*numargs;
}
