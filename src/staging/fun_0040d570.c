#include "hexplore_types.h"

typedef struct Fun0040d570Entry {
    s32 flags;
    void* owner;
    u8 reserved_08[0x64];
} Fun0040d570Entry;

extern Fun0040d570Entry DAT_004ddf18[300];
extern void FUN_0040d5b0(void* owner, Fun0040d570Entry* entry);

// @hexplore 0x0040d570
// src: EXE 0x0040d570
void FUN_0040d570(void* owner)
{
    Fun0040d570Entry* entry = DAT_004ddf18;
    s32 i;

    /* Stepping the pointer in the for header keeps the down-counted index. */
    for (i = 0; i < 300; i++, entry++) {
        if (entry->flags != 0 && (entry->owner == owner || owner == 0)) {
            FUN_0040d5b0(owner, entry);
        }
    }
}
