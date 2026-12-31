#include "hexplore_types.h"

extern s32 FUN_0042b3e0(const char* path, s32 oflag);
extern s32 FUN_0042e030(s32 fd);

// @hexplore 0x00407020
// src: EXE 0x00407020
s32 FUN_00407020(const char* path)
{
    s32 fd = FUN_0042b3e0(path, 0x8000);
    if (fd == -1) {
        return 0;
    }
    FUN_0042e030(fd);
    return 1;
}
