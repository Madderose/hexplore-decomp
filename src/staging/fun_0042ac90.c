#include "hexplore_types.h"

struct Fun0042ac90Voice {
    s32 source_index;
    u8 field_04[0x08];
    u32 handle_count;
    u8 field_10[0x14];
    s32 handles[11];
    s32 active;
};

// @sym _DAT_004eb2b8 0x004eb2b8
extern struct Fun0042ac90Voice DAT_004eb2b8[10];
extern void FUN_00422970(s32 handle);

// @hexplore 0x0042ac90
// src: EXE 0x0042ac90
s32 FUN_0042ac90(s32 index)
{
    u32 i;

    if (index == -1 || DAT_004eb2b8[index].active == 0) {
        return -1;
    }
    for (i = 0; i < DAT_004eb2b8[index].handle_count; i++) {
        if (DAT_004eb2b8[index].handles[i] != -1) {
            FUN_00422970(DAT_004eb2b8[index].handles[i]);
        }
    }
    DAT_004eb2b8[index].active = 0;
    return 0;
}
