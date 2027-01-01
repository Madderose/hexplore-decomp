#include "hexplore_types.h"

struct Fun00417e40State {
    s32 active;
    u8 pad_04[0x1cc];
    s32 handle;
    u8 pad_1d4[0x0c];
    void* resource_a;
    void* buffer;
    u8 pad_1e8[0x38];
    void* resource_b;
};

extern void FUN_004117b0(void* obj);
extern void FUN_00420e60(void* obj);
extern void FUN_00421d40(s32 handle);
extern void FUN_00415900(void* buffer);

// @hexplore 0x00417e40
// src: EXE 0x00417e40
void FUN_00417e40(struct Fun00417e40State* state)
{
    if (state->active != 0) {
        FUN_004117b0(state->resource_a);
        state->resource_a = 0;
        FUN_00420e60(state->resource_b);
        state->resource_b = 0;
        if (state->handle != -1) {
            FUN_00421d40(state->handle);
        }
        state->handle = -1;
        FUN_00415900(state->buffer);
        state->active = 0;
    }
}
