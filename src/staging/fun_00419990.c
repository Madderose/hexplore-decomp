#include "hexplore_types.h"

struct Fun00419990Entry {
    u32 flags;
    u8 reserved_04[0x0c];
    s32 key;
    u8 reserved_14[0x3bc];
};

extern struct Fun00419990Entry DAT_0044e400[4];

// @hexplore 0x00419990
// src: EXE 0x00419990
s32 FUN_00419990(s32 index, u32 flag_bits, s32 expected_key)
{
    struct Fun00419990Entry* entry;

    if (index < 0 || index >= 4) {
        return 0;
    }
    entry = &DAT_0044e400[index];
    if (entry->key != expected_key) {
        return 0;
    }
    entry->flags |= flag_bits;
    return 1;
}
