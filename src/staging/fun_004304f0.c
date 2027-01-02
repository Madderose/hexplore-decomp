#include <windows.h>
#include <stddef.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include "hexplore_types.h"

// @sym __imp__WriteFile@20 0x0059526c
// @sym __imp__GetLastError@0 0x00595304

/* Per-handle CRT record, 32 records to a block. */
typedef struct {
    long osfhnd;
    char osfile;
    char pipech;
} Fun004304f0IoInfo;

extern Fun004304f0IoInfo *DAT_0058c580[];
extern int DAT_0058c680;
extern int DAT_004e614c;
extern unsigned long DAT_004e6150;

extern long FUN_0042e100(int fh, long offset, int origin);
extern void FUN_0042e9d0(unsigned long os_error);

#define FUN_004304F0_INFO(fh) (DAT_0058c580[(fh) >> 5] + ((fh) & 31))

/* Same shape as the C runtime low-level write routine. The header set and
   the declaration order below both influence register allocation. */
// @hexplore 0x004304f0
// src: CRT_LIB write.obj::__write
int crt_write(int fh, const void *buf, unsigned cnt)
{
    int lfcount;
    int charcount;
    int written;
    DWORD dosretval;
    char ch;
    char *p = 0, *q = 0;
    char lfbuf[1025];

    if (((unsigned)fh >= (unsigned)DAT_0058c680) ||
        !(FUN_004304F0_INFO(fh)->osfile & 0x01)) {
        DAT_004e614c = 9;
        DAT_004e6150 = 0;
        return -1;
    }

    lfcount = charcount = 0;

    if (cnt == 0)
        return 0;

    if (FUN_004304F0_INFO(fh)->osfile & 0x20) {
        FUN_0042e100(fh, 0, FILE_END);
    }

    if (FUN_004304F0_INFO(fh)->osfile & 0x80) {
        p = (char *)buf;
        dosretval = 0;

        while ((unsigned)(p - (char *)buf) < cnt) {
            q = lfbuf;

            while (q - lfbuf < 1024 && (unsigned)(p - (char *)buf) < cnt) {
                ch = *p++;
                if (ch == '\n') {
                    ++lfcount;
                    *q++ = '\r';
                }
                *q++ = ch;
            }

            if (WriteFile((HANDLE)FUN_004304F0_INFO(fh)->osfhnd, lfbuf, q - lfbuf,
                          (LPDWORD)&written, NULL)) {
                charcount += written;
                if (written < q - lfbuf)
                    break;
            } else {
                dosretval = GetLastError();
                break;
            }
        }
    } else {
        if (WriteFile((HANDLE)FUN_004304F0_INFO(fh)->osfhnd, (LPVOID)buf, cnt,
                      (LPDWORD)&written, NULL)) {
            dosretval = 0;
            charcount = written;
        } else {
            dosretval = GetLastError();
        }
    }

    if (charcount == 0) {
        if (dosretval != 0) {
            if (dosretval == ERROR_ACCESS_DENIED) {
                DAT_004e614c = 9;
                DAT_004e6150 = dosretval;
            } else {
                FUN_0042e9d0(dosretval);
            }
            return -1;
        } else if ((FUN_004304F0_INFO(fh)->osfile & 0x40) && *(const char *)buf == 0x1a) {
            return 0;
        } else {
            DAT_004e614c = 28;
            DAT_004e6150 = 0;
            return -1;
        }
    } else {
        return charcount - lfcount;
    }
}
