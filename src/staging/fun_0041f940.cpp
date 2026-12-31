#include "hexplore_types.h"

typedef struct FrameEntry_0041f940 {
    u8 data[0x14];
} FrameEntry_0041f940;

typedef struct FrameSet_0041f940 {
    u8 unknown_00[0x1c];
    FrameEntry_0041f940 *entries;
} FrameSet_0041f940;

typedef struct Object_0041f940 {
    u8 unknown_00[0x18];
    FrameSet_0041f940 *frame_set;
} Object_0041f940;

extern "C" void FUN_0041f8a0(Object_0041f940 *object, FrameEntry_0041f940 *entry,
                             s32 third, s32 fourth, s32 fifth);

// Built as C++ with an inline accessor: this reproduces the original
// ecx/edx register choice for the object and its frame set.
static __inline int has_frames(const Object_0041f940 *object)
{
    return object != 0 && object->frame_set != 0;
}

// @hexplore 0x0041f940
// src: EXE 0x0041f940
extern "C" void FUN_0041f940(Object_0041f940 *object, s32 index, s32 third, s32 fourth,
                             s32 fifth)
{
    if (has_frames(object)) {
        FUN_0041f8a0(object, &object->frame_set->entries[index], third, fourth, fifth);
    }
}
