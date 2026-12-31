#include "hexplore_types.h"

extern s32 DAT_0044ba88;
extern void FUN_0041f940(s32 handle, s32 frame, s32 third, s32 fourth, s32 fifth);
extern void FUN_0041cf60(s32 target, s32 value);

// @hexplore 0x00429d30
// src: EXE 0x00429d30
void FUN_00429d30(s32 target, s32 value)
{
    FUN_0041f940(DAT_0044ba88, 0x25, target, 0, 0x186);
    FUN_0041cf60(target, value);
}
