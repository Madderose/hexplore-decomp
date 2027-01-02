#include "hexplore_types.h"

typedef struct Fun00416850Vtbl Fun00416850Vtbl;
typedef struct Fun00416850Object {
    Fun00416850Vtbl* lpVtbl;
} Fun00416850Object;

/* Layout matches a 0x6c byte surface description; only used fields named. */
struct Fun00416850Desc {
    u32 size;
    u8 unknown_04[0x24 - 0x04];
    void* surface;
    u8 unknown_28[0x6c - 0x28];
};

struct Fun00416850Vtbl {
    void* reserved[0x19];
    s32 (__stdcall *method_0x64)(Fun00416850Object* self, void* rect,
                                 struct Fun00416850Desc* desc, u32 flags,
                                 void* event);
};

extern Fun00416850Object* DAT_0044e0fc;
extern void* DAT_0044e15c;
extern HWND DAT_005730e0;

// @sym __imp__SendMessageA@16 0x0059538c
__declspec(dllimport) s32 __stdcall SendMessageA(HWND window, u32 message,
                                                 u32 wparam, s32 lparam);

// @hexplore 0x00416850
// src: EXE 0x00416850
void* ddraw_lock_back_surface(void)
{
    struct Fun00416850Desc desc;

    if (DAT_0044e15c == 0) {
        desc.size = sizeof(desc);
        if (DAT_0044e0fc->lpVtbl->method_0x64(DAT_0044e0fc, 0, &desc, 0, 0) != 0) {
            SendMessageA(DAT_005730e0, 2, 0, 0);
        }
        DAT_0044e15c = desc.surface;
    }
    return DAT_0044e15c;
}
