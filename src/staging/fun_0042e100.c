#include <windows.h>
#include "hexplore_types.h"

// @sym __imp__SetFilePointer@16 0x00595270
// @sym __imp__GetLastError@0 0x00595304

typedef struct Fun0042e100IoInfo {
    s32 os_handle;
    u8 flags;
    u8 pipe_char;
} Fun0042e100IoInfo;

extern Fun0042e100IoInfo* DAT_0058c580[];
extern u32 DAT_0058c680;
extern s32 DAT_004e614c;
extern s32 DAT_004e6150;

extern s32 FUN_0042e980(s32 file);
extern void FUN_0042e9d0(u32 os_error);

#define FUN_0042e100_INFO(file) (&DAT_0058c580[(file) >> 5][(file) & 0x1f])

// @hexplore 0x0042e100
// src: CRT_LIB lseek.obj::__lseek
s32 crt_lseek(s32 file, s32 offset, s32 origin)
{
    s32 os_handle;
    u32 position;
    u32 os_error;

    if ((u32)file < DAT_0058c680 && (FUN_0042e100_INFO(file)->flags & 1)) {
        os_handle = FUN_0042e980(file);
        if (os_handle == -1) {
            DAT_004e614c = 9;
            return -1;
        }
        position = SetFilePointer((HANDLE)os_handle, offset, NULL, origin);
        if (position == 0xffffffff) {
            os_error = GetLastError();
        } else {
            os_error = 0;
        }
        if (os_error != 0) {
            FUN_0042e9d0(os_error);
            return -1;
        }
        FUN_0042e100_INFO(file)->flags &= ~2;
        return position;
    }
    DAT_004e614c = 9;
    DAT_004e6150 = 0;
    return -1;
}
