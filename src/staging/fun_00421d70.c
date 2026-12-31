#include "hexplore_types.h"

extern s32 FUN_0042b830(void);

// @hexplore 0x00421d70
// src: EXE 0x00421d70
s32 FUN_00421d70(s32 low, s32 high)
{
    if (high == low) {
        return low;
    }
    return low + FUN_0042b830() % (high - low + 1);
}
