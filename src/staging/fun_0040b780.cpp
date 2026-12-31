#include "hexplore_types.h"

#ifdef __cplusplus
extern "C" {
#endif

struct Fun0040b780Entry {
    s32 id;
    u32 flags;
    s32 value;
    s32 count;
    s32 reserved_10;
};

// @hexplore 0x0040b780
// src: EXE 0x0040b780
s32 FUN_0040b780(struct Fun0040b780Entry* table, s32 target_id, s32 new_value)
{
    s32 i;
    s32 count;

    for (i = 0, count = table->count; i < count; i++) {
        if (table[i + 1].id == target_id) {
            table[i + 1].flags |= 0x40000000u;
            table[i + 1].value = new_value;
            return 1;
        }
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
