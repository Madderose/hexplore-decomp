#include <string.h>
#include "hexplore_types.h"

extern void* DAT_0044cdac;
extern s32 DAT_0044cdb0;
extern s32 DAT_0044cdb4;
extern s32 DAT_0044cdb8;
extern s32 DAT_0044cdbc;
extern s32 DAT_0044cdc0;
extern s32 DAT_0044cdc4;
extern s32 DAT_0044cdc8;
extern void* FUN_0042bae0(u32 size);

// @hexplore 0x004156e0
// src: EXE 0x004156e0
s32 FUN_004156e0(s32 value)
{
    if (DAT_0044cdac != 0) {
        return 0;
    }
    DAT_0044cdac = FUN_0042bae0(0x5dc0);
    if (DAT_0044cdac == 0) {
        return 0;
    }
    DAT_0044cdac = memset(DAT_0044cdac, 0, 0x5dc0);
    DAT_0044cdb0 = value;
    DAT_0044cdb4 = 0;
    DAT_0044cdb8 = 0;
    DAT_0044cdc0 = 0;
    DAT_0044cdc4 = 0;
    DAT_0044cdbc = 0;
    DAT_0044cdc8 = 0;
    return 1;
}
