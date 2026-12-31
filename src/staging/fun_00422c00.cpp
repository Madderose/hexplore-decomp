#include <windows.h>
#include <mmsystem.h>
#include "hexplore_types.h"

typedef struct Fun00422c00BufferDesc {
    DWORD size;
    DWORD flags;
    DWORD buffer_bytes;
    DWORD reserved;
    WAVEFORMATEX* format;
} Fun00422c00BufferDesc;

/* Sound device interface: the fourth slot creates a sound buffer. */
struct Fun00422c00Device {
    virtual s32 __stdcall slot_00();
    virtual s32 __stdcall slot_04();
    virtual s32 __stdcall slot_08();
    virtual s32 __stdcall create_sound_buffer(Fun00422c00BufferDesc* desc, void** out,
                                              void* outer);
};

extern "C" {

extern Fun00422c00Device* DAT_004d5e10;
extern void* DAT_004ea444;
extern u32 DAT_004ea41c;

// @hexplore 0x00422c00
// src: EXE 0x00422c00
s32 FUN_00422c00(u32 bytes)
{
    Fun00422c00BufferDesc desc;
    WAVEFORMATEX format;
    s32 result;

    if (DAT_004d5e10 != 0 && DAT_004ea444 == 0) {
        DAT_004ea41c = bytes;
        format.wFormatTag = 1;
        format.nChannels = 1;
        format.nSamplesPerSec = 11025;
        format.nAvgBytesPerSec = 22050;
        format.cbSize = sizeof(WAVEFORMATEX);
        format.nBlockAlign = 2;
        format.wBitsPerSample = 16;
        desc.size = sizeof(desc);
        desc.flags = 0xea;
        desc.buffer_bytes = bytes;
        desc.reserved = 0;
        desc.format = &format;
        result = DAT_004d5e10->create_sound_buffer(&desc, &DAT_004ea444, 0);
        switch (result) {
        case 0:
            return 0;
        default:
            return result;
        }
    }
    return -1;
}

}
