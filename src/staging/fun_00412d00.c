#include "hexplore_types.h"

struct Fun00412d00State {
    u8 field_00[0x08];
    s32 field_08;
};

extern s32 DAT_00574a18;
extern struct Fun00412d00State DAT_00573a00;
extern void FUN_004160a0(s32 handle, s32 code, s32* out);
extern void FUN_004164c0(
    struct Fun00412d00State* state,
    s32 value,
    s32 flag,
    s32 arg0,
    s32 field_08,
    s32 count
);

// @hexplore 0x00412d00
// src: EXE 0x00412d00
void FUN_00412d00(s32 arg0)
{
    s32 values[3];

    FUN_004160a0(DAT_00574a18, 0x201, values);
    if (values[0] != 0) {
        FUN_004164c0(&DAT_00573a00, values[0], 1, arg0, DAT_00573a00.field_08, 0x1e);
    }
}
