#include "hexplore_types.h"

struct Fun00422ce0Buffer;

struct Fun00422ce0Vtable {
    void *reserved_00[11];
    s32 (__stdcall *lock)(struct Fun00422ce0Buffer *self, u32 offset, u32 bytes,
                          void **first_data, u32 *first_size,
                          void **second_data, u32 *second_size, u32 flags);
    s32 (__stdcall *play)(struct Fun00422ce0Buffer *self, u32 reserved, u32 priority, u32 flags);
    s32 (__stdcall *set_position)(struct Fun00422ce0Buffer *self, u32 position);
    void *reserved_38;
    s32 (__stdcall *set_volume)(struct Fun00422ce0Buffer *self, s32 volume);
    void *reserved_40[2];
    s32 (__stdcall *stop)(struct Fun00422ce0Buffer *self);
    s32 (__stdcall *unlock)(struct Fun00422ce0Buffer *self, void *first_data, u32 first_size,
                            void *second_data, u32 second_size);
};

struct Fun00422ce0Buffer {
    const struct Fun00422ce0Vtable *vtable;
};

typedef struct Fun00422ce0Sample {
    u8 unknown_00[8];
    s32 data;
    u8 unknown_0c[4];
} Fun00422ce0Sample;

typedef struct Fun00422ce0Bank {
    Fun00422ce0Sample *samples;
    u32 sample_count;
    s32 unknown_08;
    s32 format;
} Fun00422ce0Bank;

extern "C" {
extern struct Fun00422ce0Buffer *DAT_004ea444;
extern Fun00422ce0Bank DAT_004eafc8[];
extern s32 DAT_004eb15c;
extern s32 DAT_004d5e1c;
extern s32 DAT_004d5e20;
extern s32 DAT_004eba9c;
extern s32 DAT_004ea414;
extern s32 DAT_004ea440;
extern s32 DAT_004eaec0;
extern s32 DAT_004ea41c;
extern s32 DAT_004eb158;
extern s32 DAT_004ea448;
extern s32 DAT_004d5fb8[];

extern s32 FUN_00422e90(s32 data);
extern void FUN_00423070(s32 data, void *destination, s32 offset, u32 size);

// @hexplore 0x00422ce0
// src: EXE 0x00422ce0
s32 FUN_00422ce0(s32 bank, s32 sample, s32 volume, s32 loop_count)
{
    void *first_data;
    u32 first_size;
    void *second_data;
    u32 second_size;
    Fun00422ce0Sample *samples;
    s32 result;

    if (DAT_004ea444 == 0 || bank == -1 || sample == -1) {
        return -1;
    }
    if (DAT_004eafc8[bank].sample_count <= sample) {
        return -1;
    }
    samples = DAT_004eafc8[bank].samples;
    DAT_004eb15c = loop_count;
    DAT_004d5e1c = volume;
    if (DAT_004eba9c != 0) {
        DAT_004ea444->vtable->stop(DAT_004ea444);
        DAT_004ea444->vtable->set_position(DAT_004ea444, 0);
    }
    DAT_004ea414 = samples[sample].data;
    DAT_004ea440 = DAT_004eafc8[bank].format;
    result = DAT_004eaec0 = FUN_00422e90(DAT_004ea414);
    DAT_004d5e20 = 0;
    if (result == -1) {
        return result;
    }
    result = DAT_004ea444->vtable->lock(DAT_004ea444, 0, DAT_004ea41c, &first_data,
                                        &first_size, &second_data, &second_size, 0);
    if (result != 0) {
        return result;
    }
    FUN_00423070(DAT_004ea414, first_data, 0, first_size);
    DAT_004ea444->vtable->unlock(DAT_004ea444, first_data, first_size, second_data, second_size);
    DAT_004ea444->vtable->set_volume(DAT_004ea444, -DAT_004d5fb8[-volume]);
    DAT_004ea444->vtable->play(DAT_004ea444, 0, 0, 1);
    DAT_004eba9c = 1;
    if (DAT_004ea41c >= DAT_004eaec0) {
        result = DAT_004eaec0;
        DAT_004eb158 = result;
        DAT_004ea448 = result;
    } else {
        result = DAT_004ea41c;
        DAT_004eb158 = result;
        DAT_004ea448 = 0;
    }
    return result;
}
}
