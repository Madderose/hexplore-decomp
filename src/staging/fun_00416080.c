#include "hexplore_types.h"

extern void FUN_00415900(void* ptr);

// @hexplore 0x00416080
// src: EXE 0x00416080
void FUN_00416080(void** ptr_slot)
{
    if (*ptr_slot != 0) {
        FUN_00415900(*ptr_slot);
    }
    *ptr_slot = 0;
}
