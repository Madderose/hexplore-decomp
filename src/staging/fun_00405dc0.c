#include "hexplore_types.h"

typedef struct Fun00405dc0Object Fun00405dc0Object;

/* IUnknown-shaped vtable: Release is the third slot. */
typedef struct Fun00405dc0Vtbl {
    s32 (__stdcall *QueryInterface)(Fun00405dc0Object* self, const void* iid, void** out);
    u32 (__stdcall *AddRef)(Fun00405dc0Object* self);
    u32 (__stdcall *Release)(Fun00405dc0Object* self);
} Fun00405dc0Vtbl;

struct Fun00405dc0Object {
    Fun00405dc0Vtbl* lpVtbl;
};

extern Fun00405dc0Object* DAT_0044e0f4;
extern Fun00405dc0Object* DAT_0044e0f8;
extern Fun00405dc0Object* DAT_0044e0fc;

// @hexplore 0x00405dc0
// src: EXE 0x00405dc0
void ddraw_release_surfaces(void)
{
    if (DAT_0044e0f4 != 0) {
        if (DAT_0044e0f8 != 0) {
            DAT_0044e0f8->lpVtbl->Release(DAT_0044e0f8);
            DAT_0044e0f8 = 0;
        }
        if (DAT_0044e0fc != 0) {
            DAT_0044e0fc->lpVtbl->Release(DAT_0044e0fc);
            DAT_0044e0fc = 0;
        }
        DAT_0044e0f4->lpVtbl->Release(DAT_0044e0f4);
        DAT_0044e0f4 = 0;
    }
}
