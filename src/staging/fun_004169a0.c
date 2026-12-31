#include "hexplore_types.h"

struct Fun004169a0PaletteVtbl {
    void* slots[6];
    s32 (__stdcall *set_entries)(void* self, u32 flags, u32 start, u32 count, u32* entries);
};

struct Fun004169a0Palette {
    struct Fun004169a0PaletteVtbl* vtbl;
};

extern s32 DAT_0044e104;
extern struct Fun004169a0Palette* DAT_0044e100;
extern u32 DAT_00573530[0x100];
extern u32 DAT_005730f0[0x100];

// @hexplore 0x004169a0
// src: EXE 0x004169a0
void FUN_004169a0(void)
{
    s32 i;

    if (DAT_0044e104 == 1 && DAT_0044e100 != 0) {
        DAT_0044e100->vtbl->set_entries(DAT_0044e100, 0, 0, 0x100, DAT_00573530);
        for (i = 0; i < 0x100; i++) {
            DAT_005730f0[i] = DAT_00573530[i];
        }
    }
}
