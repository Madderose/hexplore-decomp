#include "hexplore_types.h"

typedef struct Fun00422190Buffer Fun00422190Buffer;

typedef struct Fun00422190Vtbl {
    void* slot_00;
    void* slot_04;
    u32 (__stdcall *release)(Fun00422190Buffer* self);
    void* slot_0c;
    void* slot_10;
    void* slot_14;
    void* slot_18;
    void* slot_1c;
    void* slot_20;
    s32 (__stdcall *get_status)(Fun00422190Buffer* self, u32* status);
} Fun00422190Vtbl;

struct Fun00422190Buffer {
    Fun00422190Vtbl* vtbl;
};

typedef struct Fun00422190Channel {
    s32 sound_index;
    s32 reserved_04;
    Fun00422190Buffer* buffer;
    u8 reserved_0c[0x0c];
    s32 field_18;
    s32 reserved_1c;
} Fun00422190Channel;

typedef struct Fun00422190Sound {
    s32 active_count;
    u8 reserved_04[0x18];
} Fun00422190Sound;

// @sym _DAT_004eaec8 0x004eaec8
extern Fun00422190Channel DAT_004eaec8[8];
extern Fun00422190Sound DAT_004ea614[];

// @hexplore 0x00422190
// src: EXE 0x00422190
void FUN_00422190(void)
{
    u32 status;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (DAT_004eaec8[i].buffer != 0
            && DAT_004eaec8[i].buffer->vtbl->get_status(DAT_004eaec8[i].buffer, &status) == 0
            && !(status & 1)
            && DAT_004eaec8[i].buffer->vtbl->release(DAT_004eaec8[i].buffer) == 0) {
            DAT_004eaec8[i].buffer = 0;
            DAT_004eaec8[i].field_18 = -1;
            DAT_004ea614[DAT_004eaec8[i].sound_index].active_count--;
        }
    }
}
