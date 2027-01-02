#include <windows.h>
#include <stdarg.h>

#include "hexplore_types.h"

struct Fun0042b400IoInfo {
    s32 os_handle;
    char flags;
    char pipe_char;
};

// @sym __imp__CreateFileA@28 0x00595258
// @sym __imp__GetLastError@0 0x00595304
// @sym __imp__GetFileType@4 0x005952d4
// @sym __imp__CloseHandle@4 0x00595264

extern s32 DAT_004e614c;
extern s32 DAT_004e6150;
extern s32 DAT_004e6154;
extern s32 DAT_004e6360;
extern struct Fun0042b400IoInfo* DAT_0058c580[];

extern s32 FUN_0042e780(void);
extern void FUN_0042e9d0(u32 os_error);
extern void FUN_0042e840(s32 handle, s32 os_handle);
extern s32 FUN_0042e100(s32 handle, s32 offset, s32 origin);
extern s32 FUN_0042e030(s32 handle);
extern s32 FUN_0042e330(s32 handle, char* buffer, s32 count);
extern s32 FUN_0042e1c0(s32 handle, s32 size);

#define IO_INFO(handle) (DAT_0058c580[(handle) >> 5] + ((handle) & 0x1f))

// @hexplore 0x0042b400
// src: CRT_LIB open.obj::__sopen
s32 crt_sopen(const char* path, s32 open_flags, s32 share_flags, ...)
{
    s32 handle;
    s32 end_position;
    char last_char;
    char file_flags;
    va_list args;
    s32 permission;
    HANDLE os_handle;
    DWORD access;
    DWORD share;
    DWORD creation;
    DWORD attributes;
    DWORD device_type;
    SECURITY_ATTRIBUTES security;

    security.nLength = sizeof(security);
    security.lpSecurityDescriptor = NULL;
    security.bInheritHandle = FALSE;
    if (!(open_flags & 0x80)) {
        security.bInheritHandle = TRUE;
    }

    if (open_flags & 0x8000) {
        file_flags = 0;
    } else if (open_flags & 0x4000) {
        file_flags = (char)0x80;
    } else {
        file_flags = (char)(DAT_004e6360 == 0x8000 ? 0 : 0x80);
    }

    switch (open_flags & 3) {
    case 0:
        access = GENERIC_READ;
        break;
    case 1:
        access = GENERIC_WRITE;
        break;
    case 2:
        access = GENERIC_READ | GENERIC_WRITE;
        break;
    default:
        DAT_004e614c = 22;
        DAT_004e6150 = 0;
        return -1;
    }

    switch (share_flags) {
    case 0x10:
        share = 0;
        break;
    case 0x20:
        share = FILE_SHARE_READ;
        break;
    case 0x30:
        share = FILE_SHARE_WRITE;
        break;
    case 0x40:
        share = FILE_SHARE_READ | FILE_SHARE_WRITE;
        break;
    default:
        DAT_004e614c = 22;
        DAT_004e6150 = 0;
        return -1;
    }

    switch (open_flags & 0x700) {
    case 0:
    case 0x400:
        creation = OPEN_EXISTING;
        break;
    case 0x100:
        creation = OPEN_ALWAYS;
        break;
    case 0x200:
    case 0x600:
        creation = TRUNCATE_EXISTING;
        break;
    case 0x300:
        creation = CREATE_ALWAYS;
        break;
    case 0x500:
    case 0x700:
        creation = CREATE_NEW;
        break;
    default:
        DAT_004e614c = 22;
        DAT_004e6150 = 0;
        return -1;
    }

    attributes = FILE_ATTRIBUTE_NORMAL;
    if (open_flags & 0x100) {
        va_start(args, share_flags);
        permission = va_arg(args, s32);
        va_end(args);
        if (!((permission & ~DAT_004e6154) & 0x80)) {
            attributes = FILE_ATTRIBUTE_READONLY;
        }
    }
    if (open_flags & 0x40) {
        attributes |= FILE_FLAG_DELETE_ON_CLOSE;
        access |= DELETE;
    }
    if (open_flags & 0x1000) {
        attributes |= FILE_ATTRIBUTE_TEMPORARY;
    }
    if (open_flags & 0x20) {
        attributes |= FILE_FLAG_SEQUENTIAL_SCAN;
    } else if (open_flags & 0x10) {
        attributes |= FILE_FLAG_RANDOM_ACCESS;
    }

    if ((handle = FUN_0042e780()) == -1) {
        DAT_004e614c = 24;
        DAT_004e6150 = 0;
        return -1;
    }

    if ((os_handle = CreateFileA(path, access, share, &security, creation, attributes, NULL)) ==
        INVALID_HANDLE_VALUE) {
        FUN_0042e9d0(GetLastError());
        return -1;
    }

    if ((device_type = GetFileType(os_handle)) == FILE_TYPE_UNKNOWN) {
        CloseHandle(os_handle);
        FUN_0042e9d0(GetLastError());
        return -1;
    }

    if (device_type == FILE_TYPE_CHAR) {
        file_flags |= 0x40;
    } else if (device_type == FILE_TYPE_PIPE) {
        file_flags |= 0x08;
    }

    FUN_0042e840(handle, (s32)os_handle);

    file_flags |= 0x01;
    IO_INFO(handle)->flags = file_flags;

    if (!(file_flags & 0x48) && (file_flags & 0x80) && (open_flags & 2)) {
        if ((end_position = FUN_0042e100(handle, -1, 2)) == -1) {
            if (DAT_004e6150 != 131) {
                FUN_0042e030(handle);
                return -1;
            }
        } else {
            last_char = 0;
            if (FUN_0042e330(handle, &last_char, 1) == 0 && last_char == 26) {
                if (FUN_0042e1c0(handle, end_position) == -1) {
                    FUN_0042e030(handle);
                    return -1;
                }
            }
            if (FUN_0042e100(handle, 0, 0) == -1) {
                FUN_0042e030(handle);
                return -1;
            }
        }
    }

    if (!(file_flags & 0x48) && (open_flags & 0x08)) {
        IO_INFO(handle)->flags |= 0x20;
    }

    return handle;
}
