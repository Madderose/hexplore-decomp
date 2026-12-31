/* <windows.h> is needed: without it MSVC rotates the loop registers. */
#include <windows.h>
#include "hexplore_types.h"

/* Built as C++: the C front end swaps the compare operands in the loop. */

typedef struct Fun00422260Buffer Fun00422260Buffer;

typedef struct Fun00422260Vtbl {
    void* slot_00;
    void* slot_04;
    u32 (__stdcall *release)(Fun00422260Buffer* self);
} Fun00422260Vtbl;

struct Fun00422260Buffer {
    Fun00422260Vtbl* vtbl;
};

typedef struct Fun00422260Sound {
    Fun00422260Buffer* buffer;
    u32 last_used;
    u32 size;
    u8 field_0c[0x04];
    s32 active_count;
    s32 field_14;
    u8 field_18[0x04];
} Fun00422260Sound;

extern "C" {

// @sym _DAT_004ea604 0x004ea604
extern Fun00422260Sound DAT_004ea604[80];
extern u32 DAT_004ea410;

// @hexplore 0x00422260
// src: EXE 0x00422260
s32 FUN_00422260(void)
{
    u32 oldest = 0xffffffff;
    s32 best = 0;
    s32 i;

    for (i = 0; i < 80; i++) {
        if (DAT_004ea604[i].buffer == 0) {
            return i;
        }
        if (DAT_004ea604[i].active_count == 0 && DAT_004ea604[i].last_used < oldest) {
            oldest = DAT_004ea604[i].last_used;
            best = i;
        }
    }
    if (oldest != 0xffffffff
        && DAT_004ea604[best].buffer->vtbl->release(DAT_004ea604[best].buffer) == 0) {
        DAT_004ea410 -= DAT_004ea604[best].size;
        DAT_004ea604[best].buffer = 0;
        DAT_004ea604[best].field_14 = -1;
        return best;
    }
    return -1;
}

}
