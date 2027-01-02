#include <windows.h>
#include "hexplore_types.h"

extern "C" {

struct Fun004220d0Buffer;

struct Fun004220d0Vtbl {
    void* slot_00;
    void* slot_04;
    u32 (__stdcall *release)(struct Fun004220d0Buffer* self);
    void* slot_0c[15];
    s32 (__stdcall *stop)(struct Fun004220d0Buffer* self);
};

struct Fun004220d0Buffer {
    struct Fun004220d0Vtbl* vtbl;
};

struct Fun004220d0Channel {
    s32 sound_index;
    s32 priority;
    struct Fun004220d0Buffer* buffer;
    u8 reserved_0c[0x0c];
    s32 field_18;
    u8 flags;
    u8 reserved_1d[3];
};

struct Fun004220d0Sound {
    s32 active_count;
    u8 reserved_04[0x18];
};

// @sym _DAT_004eaec8 0x004eaec8
extern struct Fun004220d0Channel DAT_004eaec8[8];
extern struct Fun004220d0Sound DAT_004ea614[];
extern void FUN_00422190(void);

// @hexplore 0x004220d0
// src: EXE 0x004220d0
s32 FUN_004220d0(void)
{
    s32 free_index = -1;
    s32 i;

    FUN_00422190();
    for (i = 0; i < 8; i++) {
        if (!DAT_004eaec8[i].buffer) {
            free_index = i;
        }
    }
    s32 best_priority = -1;
    s32 best_index;
    if (free_index == -1) {
        for (i = 0; i < 8; i++) {
            s32 priority = DAT_004eaec8[i].priority;
            if (DAT_004eaec8[i].flags & 0x80) {
                priority = 0;
            }
            if (priority > best_priority) {
                best_priority = DAT_004eaec8[i].priority;
                best_index = i;
            }
        }
        if (DAT_004eaec8[best_index].buffer->vtbl->stop(DAT_004eaec8[best_index].buffer) == 0
            && DAT_004eaec8[best_index].buffer->vtbl->release(DAT_004eaec8[best_index].buffer) == 0) {
            DAT_004eaec8[best_index].buffer = 0;
            DAT_004eaec8[best_index].field_18 = -1;
            DAT_004ea614[DAT_004eaec8[best_index].sound_index].active_count--;
            free_index = best_index;
        }
    }
    return free_index;
}

}
