#include "hexplore_types.h"

struct Fun00423770Sound;

struct Fun00423770SoundVtbl {
    void* reserved_00[15];
    s32 (__stdcall* set_volume)(struct Fun00423770Sound* self, s32 volume);
};

struct Fun00423770Sound {
    struct Fun00423770SoundVtbl* vtbl;
};

extern s32 DAT_004eba9c;
extern s32 DAT_004d5e1c;
extern s32 DAT_004d5fb8[];
extern struct Fun00423770Sound* DAT_004ea444;

// @hexplore 0x00423770
// src: EXE 0x00423770
s32 FUN_00423770(s32 level)
{
    if (DAT_004eba9c != 0) {
        DAT_004d5e1c = level;
        DAT_004ea444->vtbl->set_volume(DAT_004ea444, -DAT_004d5fb8[-level]);
        return 0;
    }
    return -1;
}
