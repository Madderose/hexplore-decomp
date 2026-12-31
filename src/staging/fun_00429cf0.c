#include "hexplore_types.h"

extern s32 DAT_0044ba88;

extern void FUN_0041f940(s32 handle, s32 frame, s32 target, s32 fourth, s32 fifth);
extern void FUN_0041cd70(s32 target, s32 object);
extern void FUN_0040c7d0(s32 target, s32 object);

// @hexplore 0x00429cf0
// src: EXE 0x00429cf0
void FUN_00429cf0(s32 target, s32 object)
{
    FUN_0041f940(DAT_0044ba88, 0x24, target, 0, 0);
    FUN_0041cd70(target, object);
    FUN_0040c7d0(target, object);
}
