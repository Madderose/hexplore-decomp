#include "hexplore_types.h"

typedef struct Fun0042d370Stream {
    u8* cursor;
    s32 remaining;
} Fun0042d370Stream;

extern s32 FUN_00430370(Fun0042d370Stream* stream);

// @hexplore 0x0042d370
// src: CRT_LIB input.obj::__inc
s32 crt_inc(Fun0042d370Stream* stream)
{
    if (--stream->remaining >= 0) {
        return *stream->cursor++;
    }
    return FUN_00430370(stream);
}
