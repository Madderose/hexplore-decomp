#include <windows.h>
#include "hexplore_types.h"

typedef struct Fun00421470Surface Fun00421470Surface;

/* DirectDraw-surface-shaped vtable: Blt is the sixth slot. */
typedef struct Fun00421470Vtbl {
    s32 (__stdcall *QueryInterface)(Fun00421470Surface* self, const void* iid, void** out);
    u32 (__stdcall *AddRef)(Fun00421470Surface* self);
    u32 (__stdcall *Release)(Fun00421470Surface* self);
    s32 (__stdcall *AddAttachedSurface)(Fun00421470Surface* self, Fun00421470Surface* other);
    s32 (__stdcall *AddOverlayDirtyRect)(Fun00421470Surface* self, RECT* rect);
    s32 (__stdcall *Blt)(Fun00421470Surface* self, RECT* dest_rect, Fun00421470Surface* source,
                         RECT* source_rect, u32 flags, void* effects);
} Fun00421470Vtbl;

struct Fun00421470Surface {
    Fun00421470Vtbl* lpVtbl;
};

extern Fun00421470Surface* DAT_0044e0f8;
extern Fun00421470Surface* DAT_0044e0fc;
extern Fun00421470Surface* DAT_004d5dd8;
extern RECT DAT_004ea3e0;
extern RECT DAT_004ea400;

// @hexplore 0x00421470
// src: EXE 0x00421470
void FUN_00421470(s32 use_second_surface)
{
    if (use_second_surface == 0) {
        if (DAT_004ea3e0.left != -1 && DAT_004ea3e0.right != -1) {
            DAT_0044e0f8->lpVtbl->Blt(DAT_0044e0f8, &DAT_004ea3e0, DAT_004d5dd8,
                                      &DAT_004ea400, 0x1000000, 0);
        }
    } else {
        if (DAT_004ea3e0.left != -1 && DAT_004ea3e0.right != -1) {
            DAT_0044e0fc->lpVtbl->Blt(DAT_0044e0fc, &DAT_004ea3e0, DAT_004d5dd8,
                                      &DAT_004ea400, 0x1000000, 0);
        }
    }
}
