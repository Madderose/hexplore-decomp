#include "hexplore_types.h"

// @hexplore 0x00430ed0
// src: EXE 0x00430ed0
s32 FUN_00430ed0(const char* text, s32 max_length)
{
    s32 remaining = max_length;
    const char* cursor = text;

    while (remaining-- && *cursor) {
        cursor++;
    }
    if (!*cursor) {
        return cursor - text;
    }
    return max_length;
}
