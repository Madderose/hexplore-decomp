#include "hexplore_types.h"

struct Fun00411530Item {
    u8 pad_00[0x18];
    u8 index;
    u8 pad_19[0x03];
};

struct Fun00411530Ctx {
    u8 pad_00[0xd0];
    u32 field_d0;
    u32 field_d4;
    u32 field_d8;
    u32* table;
    u8 pad_e0[0x04];
    Fun00411530Item* items;
    s32 count;
};

extern "C" u32 FUN_00411590(u32* state, Fun00411530Item* item, u32 value);

// Compiled as C++ (extern "C") so MSVC 4.1 /O2 /G5 matches the prologue
// order and loop register assignment (edi=index, ebx=stride offset).
// @hexplore 0x00411530
// src: EXE 0x00411530
extern "C" void FUN_00411530(Fun00411530Ctx* ctx)
{
    for (s32 i = 0; i < ctx->count; i++) {
        ctx->field_d8 = FUN_00411590(
            &ctx->field_d0,
            &ctx->items[i],
            ctx->table[ctx->items[i].index]);
    }
}
