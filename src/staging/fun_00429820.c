#include "hexplore_types.h"

typedef struct Fun00429820Target {
    u8 reserved_00[0x04];
    s32 active;
    u8 reserved_08[0xF8];
    void *buffer;
} Fun00429820Target;

typedef struct Fun00429820Entry {
    s32 flags;
    Fun00429820Target *owner;
    u8 reserved_08[0x64];
} Fun00429820Entry;

extern Fun00429820Entry DAT_004ddf18[300];

extern void FUN_0040ca60(Fun00429820Entry *entry);
extern void FUN_00411350(Fun00429820Target *target);
extern void FUN_00415900(void *buffer);

// @hexplore 0x00429820
// src: EXE 0x00429820
void FUN_00429820(Fun00429820Target *target)
{
    Fun00429820Entry *entry;
    s32 i;

    if (target->active != 0) {
        entry = DAT_004ddf18;
        i = 300;
        do {
            if (entry->flags != 0 && entry->owner == target) {
                FUN_0040ca60(entry);
            }
            entry++;
            i--;
        } while (i != 0);
        FUN_00411350(target);
        if (target->buffer != 0) {
            FUN_00415900(target->buffer);
        }
        target->buffer = 0;
        target->active = 1;
    }
}
