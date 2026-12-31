/* <windows.h> is needed: without it MSVC swaps eax/ecx in the loop. */
#include <windows.h>
#include "hexplore_types.h"

typedef struct Fun00422200Sound {
    void* buffer;
    u32 last_used;
    u32 size;
    u8 field_0c[0x04];
    s32 active_count;
    s32 field_14;
    u8 field_18[0x04];
} Fun00422200Sound;

// @sym _DAT_004ea604 0x004ea604
extern Fun00422200Sound DAT_004ea604[80];

extern s32 FUN_00422260(void);
extern void FUN_00422300(s32 id, s32 slot, s32 arg2);

// @hexplore 0x00422200
// src: EXE 0x00422200
void FUN_00422200(s32 id, s32 arg2)
{
    s32 empty_slot = -1;
    s32 i;

    for (i = 0; i < 80; i++) {
        if (DAT_004ea604[i].field_14 == id) {
            return;
        }
        if (DAT_004ea604[i].buffer == 0) {
            empty_slot = i;
        }
    }
    if (empty_slot != -1) {
        FUN_00422300(id, empty_slot, arg2);
    } else {
        FUN_00422300(id, FUN_00422260(), arg2);
    }
}
