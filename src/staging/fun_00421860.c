#include <windows.h>
#include <mmsystem.h>
#include "hexplore_types.h"

typedef struct Fun00421860Device Fun00421860Device;
typedef struct Fun00421860Buffer Fun00421860Buffer;

typedef struct Fun00421860BufferDesc {
    DWORD size;
    DWORD flags;
    DWORD buffer_bytes;
    DWORD reserved;
    WAVEFORMATEX* format;
} Fun00421860BufferDesc;

/* DirectSound-buffer-shaped vtable: SetFormat is slot 14. */
typedef struct Fun00421860BufferVtbl {
    void* unknown_00[14];
    s32 (__stdcall *set_format)(Fun00421860Buffer* self, WAVEFORMATEX* format);
} Fun00421860BufferVtbl;

struct Fun00421860Buffer {
    Fun00421860BufferVtbl* lpVtbl;
};

/* DirectSound-device-shaped vtable. */
typedef struct Fun00421860DeviceVtbl {
    void* unknown_00[2];
    u32 (__stdcall *release)(Fun00421860Device* self);
    s32 (__stdcall *create_sound_buffer)(Fun00421860Device* self, Fun00421860BufferDesc* desc,
                                         Fun00421860Buffer** out, void* outer);
    void* unknown_10[2];
    s32 (__stdcall *set_cooperative_level)(Fun00421860Device* self, void* window, u32 level);
} Fun00421860DeviceVtbl;

struct Fun00421860Device {
    Fun00421860DeviceVtbl* lpVtbl;
};

typedef struct Fun00421860Stream {
    s32 id;
    u8 unknown_04[0xd4];
} Fun00421860Stream;

typedef struct Fun00421860Sample {
    s32 buffer;
    u8 unknown_04[0xc];
    s32 position;
    s32 owner;
    u8 unknown_18[4];
} Fun00421860Sample;

typedef struct Fun00421860Channel {
    s32 object;
    u8 unknown_04[0xc];
    s32 sample;
    u8 unknown_14[0xc];
} Fun00421860Channel;

extern Fun00421860Device* DAT_004d5e10;
extern Fun00421860Buffer* DAT_004d5e14;
extern void* DAT_004d5e18;
extern s32 DAT_004ea410;
extern s32 DAT_004ea420[8];
extern Fun00421860Stream DAT_004ea518[2];
extern Fun00421860Sample DAT_004ea604[80];
extern Fun00421860Channel DAT_004eaed0[8];
extern void* DAT_005730e0;

extern s32 FUN_004219d0(Fun00421860Device** device, void* guid);

// @hexplore 0x00421860
// src: EXE 0x00421860
s32 FUN_00421860(void* guid, void* config)
{
    Fun00421860BufferDesc desc;
    WAVEFORMATEX format;
    s32 i;

    if (DAT_004d5e10 != 0)
        return -1;
    if (config)
        DAT_004d5e18 = config;
    DAT_004ea410 = 0;
    for (i = 0; i < 2; i++)
        DAT_004ea518[i].id = -1;
    for (i = 0; i < 80; i++) {
        DAT_004ea604[i].buffer = 0;
        DAT_004ea604[i].position = 0;
        DAT_004ea604[i].owner = -1;
    }
    for (i = 0; i < 8; i++) {
        DAT_004eaed0[i].object = 0;
        DAT_004eaed0[i].sample = -1;
    }
    for (i = 0; i < 8; i++)
        DAT_004ea420[i] = 100;

    if (FUN_004219d0(&DAT_004d5e10, guid) == 0) {
        DAT_004d5e10->lpVtbl->set_cooperative_level(DAT_004d5e10, DAT_005730e0, 3);
        desc.size = sizeof(desc);
        desc.flags = 1;
        desc.buffer_bytes = 0;
        desc.reserved = 0;
        desc.format = 0;
        if (DAT_004d5e10->lpVtbl->create_sound_buffer(DAT_004d5e10, &desc, &DAT_004d5e14, 0) == 0) {
            format.wFormatTag = 1;
            format.nChannels = 2;
            format.nSamplesPerSec = 11025;
            format.nAvgBytesPerSec = 44100;
            format.nBlockAlign = 4;
            format.wBitsPerSample = 16;
            format.cbSize = 0;
            if (DAT_004d5e14->lpVtbl->set_format(DAT_004d5e14, &format) == 0)
                return 0;
            DAT_004d5e10->lpVtbl->release(DAT_004d5e10);
            DAT_004d5e10 = 0;
        }
    }
    return -1;
}
