#include "hexplore_types.h"

struct Fun00422b50Vtbl {
    void* slot_00;
    void* slot_04;
    void* slot_08;
    void* slot_0c;
    void* slot_10;
    void* slot_14;
    void* slot_18;
    void* slot_1c;
    void* slot_20;
    s32 (__stdcall *get_status)(void* self, u32* status);
    void* slot_28;
    void* slot_2c;
    void* slot_30;
    void* slot_34;
    void* slot_38;
    s32 (__stdcall *set_volume)(void* self, s32 volume);
};

struct Fun00422b50Buffer {
    struct Fun00422b50Vtbl* vtbl;
};

struct Fun00422b50Channel {
    struct Fun00422b50Buffer* buffer;
    u8 reserved_04[0x11];
    u8 flags_15;
    u8 reserved_16[0x0a];
};

extern s32 DAT_004d5e10;
extern struct Fun00422b50Channel DAT_004eaed0[8];
extern struct Fun00422b50Channel DAT_004eafd0;

// @hexplore 0x00422b50
// src: EXE 0x00422b50
s32 FUN_00422b50(void)
{
    u32 status;
    struct Fun00422b50Channel* channel;

    if (DAT_004d5e10 != 0) {
        channel = DAT_004eaed0;
        do {
            if (channel->buffer != 0) {
                if (channel->buffer->vtbl->get_status(channel->buffer, &status) == 0) {
                    if (status & 1) {
                        channel->buffer->vtbl->set_volume(channel->buffer, -10000);
                        channel->flags_15 |= 2;
                    }
                }
            }
            channel++;
        } while (channel < &DAT_004eafd0);
    }
    return 1;
}
