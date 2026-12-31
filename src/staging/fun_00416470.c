#include "hexplore_types.h"

extern void FUN_00415900(void *ptr);

// @hexplore 0x00416470
// src: EXE 0x00416470
void FUN_00416470(void **ptr)
{
    if (*ptr != 0) {
        FUN_00415900(*ptr);
    }
    *ptr = 0;
}
