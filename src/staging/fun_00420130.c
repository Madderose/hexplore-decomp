#include "hexplore_types.h"

struct Fun00420130Buffer {
    s32 data;
    s32 unknown_04;
    s32 unknown_08;
};

extern s32 FUN_004157d0(s32 first, s32 second);

// @hexplore 0x00420130
// src: EXE 0x00420130
void FUN_00420130(struct Fun00420130Buffer* buffer, s32 count)
{
    buffer->data = FUN_004157d0(count << 7, 0x8005);
    buffer->unknown_04 = 0;
    buffer->unknown_08 = 0;
}
