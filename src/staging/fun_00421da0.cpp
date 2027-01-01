#include "hexplore_types.h"

extern "C" {

struct Fun00421da0Buffer {
    virtual void __stdcall slot_00();
    virtual void __stdcall slot_04();
    virtual void __stdcall slot_08();
    virtual void __stdcall slot_0c();
    virtual void __stdcall slot_10();
    virtual void __stdcall slot_14();
    virtual void __stdcall slot_18();
    virtual void __stdcall slot_1c();
    virtual void __stdcall slot_20();
    virtual void __stdcall slot_24();
    virtual void __stdcall slot_28();
    virtual void __stdcall slot_2c();
    virtual s32 __stdcall play(u32 reserved, u32 priority, u32 flags);
    virtual void __stdcall slot_34();
    virtual void __stdcall slot_38();
    virtual s32 __stdcall set_volume(s32 volume);
    virtual s32 __stdcall set_pan(s32 pan);
    virtual s32 __stdcall set_frequency(u32 frequency);
};

struct Fun00421da0Device {
    virtual void __stdcall slot_00();
    virtual void __stdcall slot_04();
    virtual void __stdcall slot_08();
    virtual void __stdcall slot_0c();
    virtual void __stdcall slot_10();
    virtual s32 __stdcall duplicate_buffer(Fun00421da0Buffer *source,
                                           Fun00421da0Buffer **duplicate);
};

struct Fun00421da0Sample {
    s32 min_frequency;
    s32 max_frequency;
    s32 data;
    u8 volume;
    u8 flags;
    u8 pan_mode;
    u8 reserved_0f;
};

struct Fun00421da0Bank {
    struct Fun00421da0Sample *samples;
    u32 sample_count;
    s32 reserved_08;
    s32 format;
};

struct Fun00421da0Cache {
    u32 serial;
    struct Fun00421da0Buffer *buffer;
    u32 last_time;
    u32 size;
    u32 frequency;
    s32 play_count;
    s32 reserved_18;
};

struct Fun00421da0Channel {
    s32 cache_index;
    u32 serial;
    struct Fun00421da0Buffer *buffer;
    u32 start_time;
    u32 end_time;
    s32 mode;
    s32 handle;
    u8 flags;
    u8 no_pause;
    u8 sample_volume;
    u8 volume;
};

extern struct Fun00421da0Device *DAT_004d5e10;
extern struct Fun00421da0Bank DAT_004eafc8[];
extern struct Fun00421da0Cache DAT_004ea600[];
extern struct Fun00421da0Channel DAT_004eaec8[];
extern s32 DAT_004ea420[];
extern s32 DAT_004d5fb8[];
extern s32 DAT_004d5e28[];
extern s32 DAT_004d5fbc;
extern char DAT_004d5fc0[];

extern s32 FUN_004220d0(void);
extern s32 FUN_00422200(s32 data, s32 format);
extern s32 FUN_00421d70(s32 low, s32 high);
extern u32 FUN_00416b10(void);
extern s32 FUN_0042b370(char *buffer, const char *format, ...);

/*
 * Plays a sample from a loaded bank on a free channel and returns the channel
 * handle, or -1. The top bit of the sample index marks a sound that is not
 * paused with the others.
 */
// @hexplore 0x00421da0
// src: EXE 0x00421da0
s32 FUN_00421da0(s32 bank, u32 sample, s32 volume)
{
    s32 no_pause = 0;
    struct Fun00421da0Sample *samples;
    s32 channel;
    s32 slot;
    s32 result;
    u32 frequency;
    char message[252];

    if (sample & 0x80000000) {
        no_pause = 1;
        sample &= 0x7fffffff;
    }
    if (DAT_004d5e10 != 0 && bank != -1) {
        if (DAT_004eafc8[bank].sample_count <= sample) {
            return -1;
        }
        samples = DAT_004eafc8[bank].samples;
        channel = FUN_004220d0();
        if (channel != -1) {
            slot = FUN_00422200(samples[sample].data, DAT_004eafc8[bank].format);
            if (slot != -1) {
                result = DAT_004d5e10->duplicate_buffer(DAT_004ea600[slot].buffer,
                                                        &DAT_004eaec8[channel].buffer);
                if (result == 0) {
                    if (volume < 0) {
                        volume = 0;
                    }
                    if (volume > 100) {
                        volume = 100;
                    }
                    DAT_004eaec8[channel].volume =
                        DAT_004ea420[samples[sample].flags & ~0x80] * samples[sample].volume
                        * volume / 10000;
                    DAT_004eaec8[channel].buffer->set_volume(
                        -DAT_004d5fb8[-DAT_004eaec8[channel].volume]);
                    if (samples[sample].pan_mode != 0) {
                        s32 pan;

                        switch (samples[sample].pan_mode) {
                        case 1:
                        case 5:
                            pan = -100;
                            break;
                        case 2:
                        case 6:
                            pan = 100;
                            break;
                        case 3:
                            pan = FUN_00421d70(-1, 1) * 100;
                            break;
                        case 4:
                            pan = FUN_00421d70(-100, 100);
                            break;
                        }
                        DAT_004eaec8[channel].buffer->set_pan(
                            pan > 0 ? DAT_004d5e28[pan] : -DAT_004d5e28[-pan]);
                    }
                    if (samples[sample].min_frequency == 0
                        && samples[sample].max_frequency == 0) {
                        frequency = DAT_004ea600[slot].frequency;
                    } else {
                        frequency = FUN_00421d70(samples[sample].min_frequency,
                                                 samples[sample].max_frequency);
                        DAT_004eaec8[channel].buffer->set_frequency(frequency);
                    }
                    u32 looping = (samples[sample].flags & 0x80) != 0;

                    if (DAT_004eaec8[channel].buffer->play(0, 0, looping) == 0) {
                        DAT_004ea600[slot].last_time = FUN_00416b10();
                        DAT_004ea600[slot].serial++;
                        DAT_004ea600[slot].play_count++;
                        DAT_004eaec8[channel].serial = DAT_004ea600[slot].serial;
                        DAT_004eaec8[channel].cache_index = slot;
                        DAT_004eaec8[channel].start_time = FUN_00416b10();
                        DAT_004eaec8[channel].end_time =
                            DAT_004eaec8[channel].start_time
                            + DAT_004ea600[slot].size * 1000 / frequency;
                        DAT_004eaec8[channel].mode = samples[sample].pan_mode;
                        DAT_004eaec8[channel].sample_volume = samples[sample].volume;
                        DAT_004eaec8[channel].handle = DAT_004d5fbc;
                        DAT_004eaec8[channel].flags = samples[sample].flags;
                        DAT_004eaec8[channel].no_pause = no_pause;
                        if (++DAT_004d5fbc == -1) {
                            DAT_004d5fbc++;
                        }
                        return DAT_004eaec8[channel].handle;
                    }
                } else {
                    FUN_0042b370(message, DAT_004d5fc0, result, DAT_004d5e10,
                                 DAT_004ea600[slot].buffer);
                    return -1;
                }
            }
        }
        return -1;
    }
    return -1;
}
}
