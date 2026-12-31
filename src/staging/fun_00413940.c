#include "hexplore_types.h"

// @hexplore 0x00413940
// src: EXE 0x00413940
s32 FUN_00413940(const char* text, s32 (*handle_token)(char* token))
{
    char token[200];
    char* out;
    const char* cursor;
    s32 quoted = 0;
    s32 count = 0;
    char current;

    cursor = text;
    out = token;
    for (;;) {
        current = *cursor;
        if (current == '"') {
            cursor++;
            quoted ^= 1;
            continue;
        }
        if (((current == ' ' || current == '\t') && !quoted) || current == '\0') {
            *out = '\0';
            if (!handle_token(token)) {
                break;
            }
            count++;
            if (*cursor == '\0') {
                break;
            }
            do {
                current = *++cursor;
            } while (current == ' ' || current == '\t');
            out = token;
        } else {
            cursor++;
            *out++ = current;
        }
    }
    return count;
}
