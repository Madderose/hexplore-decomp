#include "hexplore_types.h"

struct Fun00416490Entry {
    u8 reserved_00[0x04];
    u16 value;
};

struct Fun00416490Inner {
    u8 bytes[0x18];
    u32 offset;
};

struct Fun00416490State {
    u8 reserved_00[0x18];
    struct Fun00416490Inner* inner;
    u8 reserved_1c[0x04];
    u32 field_20;
};

// @hexplore 0x00416490
// src: EXE 0x00416490
void FUN_00416490(struct Fun00416490State* state)
{
    if (state != 0) {
        struct Fun00416490Inner* inner = state->inner;
        const struct Fun00416490Entry* entry =
            (const struct Fun00416490Entry*)(inner->bytes + inner->offset);
        state->field_20 = entry->value;
    }
}
