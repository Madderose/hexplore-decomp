#include "hexplore_types.h"

struct Fun0042a8e0State {
    u8 field_00[0x08];
    s32 field_08;
    u8 field_0c[0x10];
    s32 field_1c;
    s32 field_20;
    s32 field_24;
};

extern "C" s32 DAT_00574240;
extern "C" struct Fun0042a8e0State DAT_00573a00;
extern "C" void FUN_004165f0(
    struct Fun0042a8e0State* state,
    s32 flag,
    s32 active,
    s32* active_ptr,
    s32 field_24,
    s32 arg0,
    s32 field_08,
    s32 offset
);

// Compiled as C++ (extern "C") so MSVC 4.1 /O2 /G5 matches the imul order.
// @hexplore 0x0042a8e0
// src: EXE 0x0042a8e0
extern "C" void FUN_0042a8e0(s32 arg0)
{
    if (DAT_00574240 != 0) {
        FUN_004165f0(
            &DAT_00573a00,
            0,
            DAT_00574240,
            &DAT_00574240,
            DAT_00573a00.field_24,
            arg0,
            DAT_00573a00.field_08,
            (1 - DAT_00574240) * DAT_00573a00.field_1c
                - DAT_00573a00.field_20 * DAT_00574240
                + 0x186
        );
    }
}
