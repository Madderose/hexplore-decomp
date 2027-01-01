#include "hexplore_types.h"

extern "C" {

extern s32 FUN_00406e40(const char* path, s32 mode);
extern s32 FUN_00406f60(s32 handle);
extern void* FUN_004157d0(s32 size, s32 tag);
extern void FUN_00406fc0(s32 handle, void* buffer, s32 size);
extern void FUN_00407000(s32 handle);

// @hexplore 0x00416410
// src: EXE 0x00416410
void FUN_00416410(const char* path, void** out_buffer)
{
    s32 handle;
    s32 size;

    *out_buffer = 0;
    handle = FUN_00406e40(path, 1);
    size = FUN_00406f60(handle);
    *out_buffer = FUN_004157d0(size, 0x801a);
    FUN_00406fc0(handle, *out_buffer, size);
    FUN_00407000(handle);
}

} /* extern "C" */
