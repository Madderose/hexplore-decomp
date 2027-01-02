#include <windows.h>
#include "hexplore_types.h"

extern void FUN_00416e30(s32 first, s32 second, const char *label, s32 kind, void *value);

// @hexplore 0x00416ea0
// src: EXE 0x00416ea0
void platform_log_exception(u32 code, EXCEPTION_RECORD *record)
{
    void *address;

    FUN_00416e30(1, 0, "ExcNum:", 2, &code);
    address = record->ExceptionAddress;
    FUN_00416e30(1, 0, "ExcAdr:", 2, &address);
}
