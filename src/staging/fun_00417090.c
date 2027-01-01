#include <string.h>

#include "hexplore_types.h"

extern char DAT_00440090[];
extern char DAT_004eb78c[];
extern char DAT_004eb88c[];
extern void FUN_0042b370(char *dst, const char *format, ...);
extern s32 FUN_00407020(const char *path);

// @hexplore 0x00417090
// src: EXE 0x00417090
s32 FUN_00417090(char *path)
{
    char full_path[256];

    FUN_0042b370(full_path, DAT_00440090, DAT_004eb78c, path);
    if (FUN_00407020(full_path)) {
        strcpy(path, full_path);
        return 1;
    }
    FUN_0042b370(full_path, DAT_00440090, DAT_004eb88c, path);
    strcpy(path, full_path);
    return 0;
}
