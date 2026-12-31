#include "hexplore_types.h"

struct Fun00411350Entry {
    s32 id;
    u8 field_04[0x0c];
    s32 handle;
    u8 field_14[0x10];
    u8 active;
    u8 field_25[3];
};

extern struct Fun00411350Entry DAT_0044b120[60];
extern void FUN_00422970(s32 handle);

// @hexplore 0x00411350
// src: EXE 0x00411350
void FUN_00411350(s32 target_id)
{
    s32 index = 0;
    struct Fun00411350Entry* entry = DAT_0044b120;

    do {
        if (entry->id == target_id) {
            s32 handle;
            entry->active = 0;
            handle = entry->handle;
            if (handle != -1) {
                FUN_00422970(handle);
            }
        }
        entry++;
        index++;
    } while (index < 60);
}
