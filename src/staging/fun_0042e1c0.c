#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <io.h>
#include "hexplore_types.h"

// @sym __chkstk 0x00430aa0
// @sym __imp__SetEndOfFile@4 0x00595268
// @sym __imp__GetLastError@0 0x00595304

/* Per-handle CRT record, 32 records to a block. */
typedef struct Fun0042e1c0IoInfo {
    s32 os_handle;
    u8 flags;
    u8 pipe_char;
} Fun0042e1c0IoInfo;

extern s32 DAT_0058c680;
extern Fun0042e1c0IoInfo *DAT_0058c580[];
extern s32 DAT_004e614c;
extern s32 DAT_004e6150;

extern s32 FUN_0042e100(s32 file, s32 offset, s32 origin);
extern s32 FUN_0042e980(s32 file);
extern s32 FUN_004304f0(s32 file, const void *buffer, u32 count);
extern s32 FUN_00430a20(s32 file, s32 mode);

static __inline u8 file_flags(s32 file)
{
    return DAT_0058c580[file >> 5][file & 0x1f].flags;
}

/* Same shape as the C runtime routine that changes the size of a file. */
// @hexplore 0x0042e1c0
// src: CRT_LIB chsize.obj::__chsize
s32 crt_chsize(s32 file, s32 size)
{
    s32 end;
    s32 extend;
    s32 place;
    s32 count;
    s32 old_mode;
    s32 result = 0;

    if ((u32)file >= (u32)DAT_0058c680 || !(file_flags(file) & 1)) {
        DAT_004e614c = 9;
        return -1;
    }

    if ((place = FUN_0042e100(file, 0, SEEK_CUR)) == -1 ||
        (end = FUN_0042e100(file, 0, SEEK_END)) == -1) {
        return -1;
    }

    extend = size - end;

    if (extend > 0) {
        char buffer[0x1000];

        memset(buffer, 0, sizeof(buffer));
        old_mode = FUN_00430a20(file, 0x8000);

        do {
            count = 0x1000;
            if (extend < 0x1000) {
                count = extend;
            }
            if ((count = FUN_004304f0(file, buffer, count)) == -1) {
                if (DAT_004e6150 == 5) {
                    DAT_004e614c = 13;
                }
                result = count;
                break;
            }
        } while ((extend -= count) > 0);

        FUN_00430a20(file, old_mode);
    } else if (extend < 0) {
        FUN_0042e100(file, size, SEEK_SET);

        if ((result = SetEndOfFile((HANDLE)FUN_0042e980(file)) ? 0 : -1) == -1) {
            DAT_004e614c = 13;
            DAT_004e6150 = GetLastError();
        }
    }

    FUN_0042e100(file, place, SEEK_SET);
    return result;
}
