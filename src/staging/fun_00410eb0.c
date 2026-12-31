#include "hexplore_types.h"

struct Fun00410eb0Entry {
    u8 reserved_00[0x10];
    s32 handle;
    u8 reserved_14[0x10];
    u8 active;
    u8 reserved_25[0x03];
};

extern struct Fun00410eb0Entry DAT_0044b120[0x3c];
extern void FUN_00422970(s32 handle);

// @hexplore 0x00410eb0
// src: EXE 0x00410eb0
void FUN_00410eb0(void)
{
    struct Fun00410eb0Entry* entry = DAT_0044b120;
    s32 count = 0x3c;

    do {
        if (entry->active) {
            entry->active = 0;
            if (entry->handle != -1) {
                FUN_00422970(entry->handle);
            }
            entry->handle = -1;
        }
        entry++;
    } while (--count != 0);
}
