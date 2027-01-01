#include <windows.h>
#include <string.h>

#include "hexplore_types.h"

extern "C" {

#pragma pack(1)
struct Fun00422300Format {
    u16 format_tag;
    u16 channels;
    u32 samples_per_sec;
    u32 avg_bytes_per_sec;
    u16 block_align;
    u16 bits_per_sample;
    u16 extra_size;
};
#pragma pack()

struct Fun00422300BufferDesc {
    u32 size;
    u32 flags;
    u32 buffer_bytes;
    u32 reserved;
    struct Fun00422300Format *format;
};

struct Fun00422300Buffer {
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
    virtual s32 __stdcall lock(u32 offset, u32 bytes, void **first, u32 *first_bytes,
                               void **second, u32 *second_bytes, u32 flags);
    virtual void __stdcall slot_30();
    virtual void __stdcall slot_34();
    virtual void __stdcall slot_38();
    virtual void __stdcall slot_3c();
    virtual void __stdcall slot_40();
    virtual void __stdcall slot_44();
    virtual void __stdcall slot_48();
    virtual s32 __stdcall unlock(void *first, u32 first_bytes, void *second,
                                 u32 second_bytes);
};

struct Fun00422300Device {
    virtual void __stdcall slot_00();
    virtual void __stdcall slot_04();
    virtual void __stdcall slot_08();
    virtual s32 __stdcall create_buffer(struct Fun00422300BufferDesc *desc,
                                        Fun00422300Buffer **buffer, void *outer);
};

struct Fun00422300Bank {
    char path[200];
    s32 file;
    s32 *offsets;
    s32 count;
    u8 packed;
    u8 reserved_d5[3];
};

struct Fun00422300Cache {
    u32 serial;
    Fun00422300Buffer *buffer;
    u32 last_time;
    u32 size;
    u32 frequency;
    s32 play_count;
    s32 sample_index;
};

extern struct Fun00422300Device *DAT_004d5e10;
extern s32 DAT_004ea410;
extern struct Fun00422300Bank DAT_004ea450[];
extern struct Fun00422300Cache DAT_004ea600[];
extern char DAT_004eb160[];

extern s32 FUN_00406e40(const char *path, s32 mode);
extern s32 FUN_00406fc0(s32 handle, void *buffer, s32 size);
extern void FUN_00407000(s32 handle);
extern void FUN_004070d0(s32 handle, s32 offset, s32 origin);
extern s32 FUN_004226d0(u32 size);

// @sym __imp__lstrcpyA@8 0x00595308
// @sym __imp__lstrcatA@8 0x005952e0

// @hexplore 0x00422300
// src: EXE 0x00422300
s32 FUN_00422300(s32 sample_index, s32 cache_index, s32 bank_index)
{
    struct { u32 size; u32 id; } chunk;
    Fun00422300Buffer *buffer;
    s32 result;
    void *first;
    u32 first_bytes;
    void *second;
    u32 second_bytes;
    struct Fun00422300Format format;
    struct Fun00422300BufferDesc desc;
    char path[200];
    char name[200];
    s32 file;
    s32 wave;
    s32 found;

    buffer = 0;
    chunk.size = 0;
    result = -1;
    if (cache_index != -1) {
        file = DAT_004ea450[bank_index].file;
        if (file != -1 && DAT_004ea450[bank_index].count > sample_index) {
            if (!DAT_004ea450[bank_index].packed) {
                file = FUN_00406e40(DAT_004ea450[bank_index].path, 1);
                if (file == -1) {
                    return -1;
                }
            }
            FUN_004070d0(file, DAT_004ea450[bank_index].offsets[sample_index], 0);
            if (!DAT_004ea450[bank_index].packed) {
                lstrcpyA(path, DAT_004eb160);
                FUN_00406fc0(file, name, 200);
                lstrcpyA(path, DAT_004eb160);
                lstrcatA(path, name);
                wave = FUN_00406e40(path, 1);
                if (wave == -1) {
                    return -1;
                }
                memset(&format, 0, sizeof(format));
                FUN_00406fc0(wave, &chunk.id, 4);
                if (chunk.id == 0x46464952) {
                    FUN_00406fc0(wave, &chunk.id, 4);
                    FUN_00406fc0(wave, &chunk.id, 4);
                    if (chunk.id == 0x45564157) {
                        found = 0;
                        do {
                            FUN_00406fc0(wave, &chunk.id, 4);
                            if (FUN_00406fc0(wave, &chunk.size, 4) == -1) {
                                break;
                            }
                            switch (chunk.id) {
                            case 0x20746d66:
                                if (chunk.size > sizeof(format)) {
                                    found = 2;
                                }
                                FUN_00406fc0(wave, &format, chunk.size);
                                format.extra_size = 0;
                                break;
                            case 0x61746164:
                                found = 1;
                                break;
                            default:
                                FUN_004070d0(wave, chunk.size, 1);
                                break;
                            }
                        } while (!found);
                    }
                }
                FUN_00407000(file);
            } else {
                FUN_00406fc0(file, &format, sizeof(format));
                FUN_00406fc0(file, &chunk.size, 4);
            }
            if (chunk.size != 0) {
                if (FUN_004226d0(chunk.size)) {
                    desc.size = sizeof(desc);
                    desc.flags = 0xea;
                    desc.buffer_bytes = chunk.size;
                    desc.reserved = 0;
                    desc.format = &format;
                    if (DAT_004d5e10->create_buffer(&desc, &buffer, 0) == 0) {
                        if (buffer->lock(0, chunk.size, &first, &first_bytes, &second,
                                         &second_bytes, 0) == 0) {
                            if (chunk.size == first_bytes) {
                                if (!DAT_004ea450[bank_index].packed) {
                                    FUN_00406fc0(wave, first, chunk.size);
                                } else {
                                    FUN_00406fc0(file, first, chunk.size);
                                }
                            }
                            if (buffer->unlock(first, chunk.size, second, 0) == 0) {
                                DAT_004ea600[cache_index].buffer = buffer;
                                DAT_004ea600[cache_index].size = chunk.size;
                                DAT_004ea600[cache_index].frequency = format.samples_per_sec;
                                DAT_004ea600[cache_index].serial = 0;
                                DAT_004ea600[cache_index].sample_index = sample_index;
                                result = cache_index;
                            }
                        }
                        DAT_004ea410 += chunk.size;
                    }
                }
                if (!DAT_004ea450[bank_index].packed) {
                    FUN_00407000(wave);
                }
            } else {
                return -1;
            }
        }
    }
    return result;
}

}
