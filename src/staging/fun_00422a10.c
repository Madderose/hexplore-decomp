#include "hexplore_types.h"

typedef struct Fun00422a10Buffer Fun00422a10Buffer;

typedef struct Fun00422a10Vtbl {
    void* slots_00[15];
    s32 (__stdcall *set_volume)(Fun00422a10Buffer* self, s32 volume);
} Fun00422a10Vtbl;

struct Fun00422a10Buffer {
    Fun00422a10Vtbl* vtbl;
};

typedef struct Fun00422a10Channel {
    s32 sound_index;
    s32 reserved_04;
    Fun00422a10Buffer* buffer;
    u8 reserved_0c[0x0c];
    s32 id;
    u8 flags;
    u8 reserved_1d;
    u8 base_volume;
    u8 volume;
} Fun00422a10Channel;

extern s32 DAT_004d5e10;
// @sym _DAT_004eaec8 0x004eaec8
extern Fun00422a10Channel DAT_004eaec8[8];
extern s32 DAT_004ea420[];
extern s32 DAT_004d5fb8[];
extern void FUN_00422190(void);

// @hexplore 0x00422a10
// src: EXE 0x00422a10
s32 FUN_00422a10(s32 id, s32 scale)
{
    s32 i;

    if (DAT_004d5e10 != 0 && id != -1) {
        FUN_00422190();
        for (i = 0; i < 8; i++) {
            if (DAT_004eaec8[i].id == id) {
                DAT_004eaec8[i].volume = (u8)(DAT_004ea420[DAT_004eaec8[i].flags & ~0x80]
                    * DAT_004eaec8[i].base_volume * scale / 10000);
                return DAT_004eaec8[i].buffer->vtbl->set_volume(DAT_004eaec8[i].buffer,
                    -DAT_004d5fb8[-(s32)DAT_004eaec8[i].volume]) == 0 ? 0 : -1;
            }
        }
        return -1;
    }
    return -1;
}
