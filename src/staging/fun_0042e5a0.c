/*
 * The C runtime headers below (and the DAT_0058c680 declaration following the
 * function prototypes) are kept for MSVC 4.1 symbol-table context: they decide
 * register assignment and compare operand order in this routine.
 */
#include <windows.h>
#include <errno.h>
#include <malloc.h>
#include <stddef.h>
#include <stdlib.h>
#include <sys/types.h>
#include "hexplore_types.h"

// @sym __imp__GetStartupInfoA@4 0x005952c4
// @sym __imp__GetFileType@4 0x005952d4
// @sym __imp__GetStdHandle@4 0x005952b0
// @sym __imp__SetHandleCount@4 0x005952c0

/* Per-handle CRT record, 32 records to a block. */
typedef struct {
    long osfhnd;
    char osfile;
    char pipech;
} Fun0042e5a0IoInfo;

extern Fun0042e5a0IoInfo *DAT_0058c580[];

extern void *FUN_0042bae0(size_t size);
extern void FUN_0042bf70(int code);

extern int DAT_0058c680;

/* Same shape as the C runtime routine that sets up the low-level handle table. */
// @hexplore 0x0042e5a0
// src: CRT_LIB ioinit.obj::__ioinit
void FUN_0042e5a0(void)
{
    STARTUPINFO StartupInfo;
    int cfi_len;
    int fh;
    int i;
    Fun0042e5a0IoInfo *pio;
    char *posfile;
    UNALIGNED long *posfhnd;
    long stdfh;
    DWORD htype;

    if ((pio = (Fun0042e5a0IoInfo *)FUN_0042bae0(32 * sizeof(Fun0042e5a0IoInfo))) == NULL) {
        FUN_0042bf70(27);
    }

    DAT_0058c580[0] = pio;
    DAT_0058c680 = 32;

    for (; pio < DAT_0058c580[0] + 32; pio++) {
        pio->osfile = 0;
        pio->osfhnd = (long)INVALID_HANDLE_VALUE;
        pio->pipech = 10;
    }

    GetStartupInfo(&StartupInfo);

    if ((StartupInfo.cbReserved2 != 0) && (StartupInfo.lpReserved2 != NULL)) {
        cfi_len = *(UNALIGNED int *)(StartupInfo.lpReserved2);
        posfile = (char *)(StartupInfo.lpReserved2) + sizeof(int);
        posfhnd = (UNALIGNED long *)&posfile[cfi_len];
        cfi_len = __min(cfi_len, 2048);

        for (i = 1; DAT_0058c680 < cfi_len; i++) {
            if ((pio = (Fun0042e5a0IoInfo *)FUN_0042bae0(32 * sizeof(Fun0042e5a0IoInfo))) == NULL) {
                cfi_len = DAT_0058c680;
                break;
            }

            DAT_0058c580[i] = pio;
            DAT_0058c680 += 32;

            for (; pio < DAT_0058c580[i] + 32; pio++) {
                pio->osfile = 0;
                pio->osfhnd = (long)INVALID_HANDLE_VALUE;
                pio->pipech = 10;
            }
        }

        for (fh = 0; fh < cfi_len; fh++, posfile++, posfhnd++) {
            if ((*posfhnd != (long)INVALID_HANDLE_VALUE) &&
                (*posfile & 0x01) &&
                (GetFileType((HANDLE)*posfhnd) != FILE_TYPE_UNKNOWN)) {
                pio = DAT_0058c580[fh >> 5] + (fh & 31);
                pio->osfhnd = *posfhnd;
                pio->osfile = *posfile;
            }
        }
    }

    for (fh = 0; fh < 3; fh++) {
        pio = DAT_0058c580[0] + fh;

        if (pio->osfhnd == (long)INVALID_HANDLE_VALUE) {
            pio->osfile = (char)0x81;

            if (((stdfh = (long)GetStdHandle((fh == 0) ? STD_INPUT_HANDLE :
                    ((fh == 1) ? STD_OUTPUT_HANDLE : STD_ERROR_HANDLE)))
                    != (long)INVALID_HANDLE_VALUE) &&
                ((htype = GetFileType((HANDLE)stdfh)) != FILE_TYPE_UNKNOWN)) {
                pio->osfhnd = stdfh;
                if ((htype & 0xff) == FILE_TYPE_CHAR)
                    pio->osfile |= 0x40;
                else if ((htype & 0xff) == FILE_TYPE_PIPE)
                    pio->osfile |= 0x08;
            }
            else
                pio->osfile |= 0x40;
        }
        else {
            pio->osfile |= (char)0x80;
        }
    }

    SetHandleCount((unsigned)DAT_0058c680);
}
