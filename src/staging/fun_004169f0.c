#include "hexplore_types.h"

extern void FUN_00416e30(s32 first, s32 second, const char *label, s32 kind, void *value);
extern s32 FUN_004169e0(BOOL show);
extern void FUN_0042b180(s32 code);

// @hexplore 0x004169f0
// src: EXE 0x004169f0
void platform_exit_with_last_error(s32 error_code)
{
    FUN_00416e30(1, 0, "LastError:", 2, &error_code);
    FUN_004169e0(1);
    FUN_0042b180(-1);
}
