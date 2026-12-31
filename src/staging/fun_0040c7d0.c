#include "hexplore_types.h"

typedef struct Object_0040c7d0 {
    u8 unknown_00[0xc0];
    s32 angle;
} Object_0040c7d0;

extern s32 DAT_0044ba8c;
extern void FUN_0041f940(s32 handle, s32 frame, s32 third, s32 fourth, s32 fifth);

// The inline helper keeps the mask and shift unfolded, as in the original.
static __inline u32 frame_from_angle(const Object_0040c7d0 *object)
{
    u32 wrapped = (object->angle + 0x400) & 0x7ff;
    return wrapped >> 5;
}

// @hexplore 0x0040c7d0
// src: EXE 0x0040c7d0
void FUN_0040c7d0(s32 third, Object_0040c7d0 *object)
{
    if (DAT_0044ba8c != 0) {
        FUN_0041f940(DAT_0044ba8c, frame_from_angle(object), third, 0x22a, 0x32);
    }
}
