#include "hexplore_types.h"

extern s32 FUN_00406e40(const char* path, s32 mode);
extern s32 FUN_00406f60(s32 handle);
extern void* FUN_004157d0(s32 size, s32 tag);
extern void FUN_00406fc0(s32 handle, void* buffer, s32 size);
extern void FUN_00407000(s32 handle);

// @hexplore 0x004070f0
// src: EXE 0x004070f0
void* file_load_alloc(const char* path, s32* out_size, s32 tag)
{
    s32 handle;
    s32 size;
    void* buffer;

    handle = FUN_00406e40(path, 1);
    size = FUN_00406f60(handle);
    buffer = FUN_004157d0(size, tag);
    FUN_00406fc0(handle, buffer, size);
    FUN_00407000(handle);
    *out_size = size;
    return buffer;
}
