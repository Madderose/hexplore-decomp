#include "hexplore_types.h"

extern s32 FUN_00406e40(const char *path, s32 mode);
extern s32 FUN_00406f60(s32 handle);
extern void *FUN_004157d0(s32 size, s32 tag);
extern void FUN_00406fc0(s32 handle, void *buffer, s32 size);
extern void FUN_00407000(s32 handle);

// @hexplore 0x00416000
// src: EXE 0x00416000
void FUN_00416000(const char *path, u8 **out_buffer, s32 decrypt)
{
    s32 handle;
    u32 size;

    *out_buffer = 0;
    handle = FUN_00406e40(path, 1);
    size = (u32)FUN_00406f60(handle);
    *out_buffer = (u8 *)FUN_004157d0((s32)size, 0x8003);
    FUN_00406fc0(handle, *out_buffer, (s32)size);
    FUN_00407000(handle);
    if (decrypt != 0) {
        u8 key = 0x37;
        u8 *ptr = *out_buffer;
        u8 *end = ptr + size;
        while (ptr < end) {
            u8 b = *ptr;
            *ptr = (u8)(b ^ key);
            key = (u8)(key + b + 0x33);
            ptr++;
        }
    }
}
