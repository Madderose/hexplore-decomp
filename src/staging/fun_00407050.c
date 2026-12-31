#include <string.h>
#include "hexplore_types.h"

// @hexplore 0x00407050
// src: EXE 0x00407050
void FUN_00407050(char* path, const char* extension)
{
    s32 length = strlen(path);
    char* cursor = path + length - 1;

    while (*cursor != '.' && length != 1 && *cursor != '\\') {
        cursor--;
        length--;
    }
    if (*cursor == '.') {
        *cursor = '\0';
    }
    strcat(path, extension);
}
