#include "hexplore_types.h"

extern u8 DAT_00573a00[];
extern s32 DAT_00574a20;
extern s32 DAT_00575a64;
extern s32 DAT_0044c4f0;
extern s32 DAT_0044c4f4;

extern void FUN_004165f0(u8* context, s32 mode, s32 handle, s32* handle_slot,
                         s32 source, s32 value, s32 first, s32 second);

// @hexplore 0x00412900
// src: EXE 0x00412900
void FUN_00412900(s32 value)
{
    if (DAT_00574a20 != 0) {
        FUN_004165f0(DAT_00573a00, 0, DAT_00574a20, &DAT_00574a20,
                     DAT_00575a64, value, DAT_0044c4f0, DAT_0044c4f4);
    }
}
