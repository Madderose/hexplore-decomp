#include "hexplore_types.h"

struct Fun00419900Entry {
    u32 flags;
    u8 reserved_004[0x0c];
    s32 key;
    u8 reserved_014[0x1c8];
    s32 id;
    u8 reserved_1e0[0x1f0];
};

extern struct Fun00419900Entry DAT_0044e400[4];

// @hexplore 0x00419900
// src: EXE 0x00419900
s32 FUN_00419900(s32 expected_id, u32 flag_mask, s32 expected_key)
{
    s32 found = -1;
    s32 i = 0;
    struct Fun00419900Entry* entry = DAT_0044e400;

    while (entry < &DAT_0044e400[4]) {
        if (entry->key == expected_key &&
            (entry->id == expected_id || expected_id == 0) &&
            (entry->flags & flag_mask) != 0) {
            found = i;
            break;
        }
        entry++;
        i++;
    }
    return found;
}
