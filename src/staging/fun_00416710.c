#include <windows.h>
#include <string.h>
#include "hexplore_types.h"

typedef struct Fun00416710Surface Fun00416710Surface;

struct Fun00416710Desc {
    u32 size;
    u8 unknown_04[0x24 - 0x04];
    void* surface;
    u8 unknown_28[0x6c - 0x28];
};

struct Fun00416710BltFx {
    u32 size;
    u8 unknown_04[0x64 - 0x04];
};

/* DirectDraw-surface-shaped vtable; only the used slots are named. */
typedef struct Fun00416710Vtbl {
    void* reserved_00[5];
    s32 (__stdcall *Blt)(Fun00416710Surface* self, RECT* dest_rect, Fun00416710Surface* source,
                         RECT* source_rect, u32 flags, struct Fun00416710BltFx* effects);
    void* reserved_18[19];
    s32 (__stdcall *Lock)(Fun00416710Surface* self, RECT* rect, struct Fun00416710Desc* desc,
                          u32 flags, void* event);
    void* reserved_68[1];
    s32 (__stdcall *Restore)(Fun00416710Surface* self);
    void* reserved_70[4];
    s32 (__stdcall *Unlock)(Fun00416710Surface* self, void* surface);
} Fun00416710Vtbl;

struct Fun00416710Surface {
    Fun00416710Vtbl* lpVtbl;
};

extern s32 DAT_005730dc;
extern Fun00416710Surface* DAT_0044e0f8;
extern Fun00416710Surface* DAT_0044e0fc;
extern s32 DAT_0044e110;
extern s32 DAT_0044e114;
extern s32 DAT_004eb750;
extern s32 FUN_00406c90(const s32* value_ptr);
extern void FUN_00421130(s32 x, s32 y, s32 flags);
extern void FUN_00421470(s32 use_second_surface);

// @hexplore 0x00416710
// src: EXE 0x00416710
void FUN_00416710(const void* image)
{
    RECT rect;
    struct Fun00416710Desc desc;
    struct Fun00416710BltFx effects;
    s32 result;

    if (DAT_005730dc == 0) {
        return;
    }
    if (image != 0) {
        desc.size = sizeof(desc);
        if (DAT_0044e0fc->lpVtbl->Lock(DAT_0044e0fc, 0, &desc, 0, 0) == 0) {
            memcpy(desc.surface, image, 0x4b000);
            DAT_0044e0fc->lpVtbl->Unlock(DAT_0044e0fc, desc.surface);
        }
    }
    do {
        if (FUN_00406c90(&DAT_004eb750)) {
            FUN_00421130(DAT_0044e110, DAT_0044e114, 1);
        }
        rect.left = 0;
        rect.top = 0;
        rect.right = 640;
        rect.bottom = 480;
        memset(&effects, 0, sizeof(effects));
        effects.size = sizeof(effects);
        result = DAT_0044e0f8->lpVtbl->Blt(DAT_0044e0f8, &rect, DAT_0044e0fc, &rect,
                                           0x1000000, &effects);
        if (result == 0x887601c2) {
            result = DAT_0044e0f8->lpVtbl->Restore(DAT_0044e0f8);
            if (result != 0) {
                return;
            }
        }
    } while (result == 0x8876021c);
    if (FUN_00406c90(&DAT_004eb750)) {
        FUN_00421470(1);
    }
}
