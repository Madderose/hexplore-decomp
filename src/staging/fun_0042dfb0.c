#include "hexplore_types.h"

extern void FUN_0042df20(s32 ch, s32 context, s32* status);

// @hexplore 0x0042dfb0
// src: EXE 0x0042dfb0
void FUN_0042dfb0(const char* src, s32 count, s32 context, s32* status)
{
    while (count-- > 0) {
        FUN_0042df20((s32)*src++, context, status);
        if (*status == -1) {
            break;
        }
    }
}
