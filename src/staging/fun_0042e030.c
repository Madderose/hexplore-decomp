/* <io.h> is not used directly, but MSVC 4.1 call ordering depends on it here. */
#include <io.h>
#include <windows.h>
#include "hexplore_types.h"

// @sym __imp__CloseHandle@4 0x00595264
// @sym __imp__GetLastError@0 0x00595304

typedef struct Fun0042e030IoInfo {
    s32 os_handle;
    u8 flags;
    u8 pipe_char;
} Fun0042e030IoInfo;

extern Fun0042e030IoInfo *DAT_0058c580[];
extern u32 DAT_0058c680;
extern s32 DAT_004e614c;
extern s32 DAT_004e6150;

extern s32 FUN_0042e980(s32 file);
extern void FUN_0042e8f0(s32 file);
extern void FUN_0042e9d0(u32 os_error);

#define FUN_0042e030_INFO(file) (DAT_0058c580[(file) >> 5] + ((file) & 0x1f))

// @hexplore 0x0042e030
// src: CRT_LIB close.obj::__close
s32 crt_close(s32 file)
{
    u32 os_error;

    if ((u32)file < DAT_0058c680 && (FUN_0042e030_INFO(file)->flags & 1)) {
        if (((file == 1 || file == 2) && FUN_0042e980(2) == FUN_0042e980(1)) ||
            CloseHandle((HANDLE)FUN_0042e980(file))) {
            os_error = 0;
        } else {
            os_error = GetLastError();
        }
        FUN_0042e8f0(file);
        if (os_error != 0) {
            FUN_0042e9d0(os_error);
            return -1;
        }
        FUN_0042e030_INFO(file)->flags = 0;
        return 0;
    }
    DAT_004e614c = 9;
    DAT_004e6150 = 0;
    return -1;
}
