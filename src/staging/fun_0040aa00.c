#include "hexplore_types.h"

struct Fun0040aa00State {
    u8 reserved_00[0x20];
    u32 value;
};

extern u32 DAT_004e5f50;
extern void FUN_0040a970(void);

// @hexplore 0x0040aa00
// src: EXE 0x0040aa00
void FUN_0040aa00(struct Fun0040aa00State* state)
{
    DAT_004e5f50 = state->value;
    FUN_0040a970();
}
