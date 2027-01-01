#include <windows.h>
#include <stdio.h>
#include "hexplore_types.h"

// @sym __imp__GetTickCount@0 0x0059527c

typedef struct Fun00421130Surface Fun00421130Surface;
typedef struct Fun00421130SurfaceVtbl {
    void* reserved_000[5];
    s32 (__stdcall *blt)(Fun00421130Surface* self, RECT* dest, Fun00421130Surface* source,
                         RECT* source_rect, u32 flags, void* effects);
} Fun00421130SurfaceVtbl;
struct Fun00421130Surface {
    Fun00421130SurfaceVtbl* vtbl;
};

extern Fun00421130Surface* DAT_0044e0f8;
extern Fun00421130Surface* DAT_0044e0fc;
extern Fun00421130Surface* DAT_004d5dd8;
extern Fun00421130Surface* DAT_004d5ddc;
extern u32 DAT_004d5dd4;
extern s32 DAT_004ea3f8;
extern s32 DAT_004ea3f4;
extern s32 DAT_004ea3d8;
extern s32 DAT_004ea3f0;
extern RECT DAT_004ea3e0;
extern RECT DAT_004ea400;

// @hexplore 0x00421130
// src: EXE 0x00421130
void FUN_00421130(s32 x, s32 y, s32 to_back_buffer)
{
    if (DAT_004d5dd8 == 0 || DAT_004d5ddc == 0) {
        return;
    }
    if (!to_back_buffer) {
        if (GetTickCount() - DAT_004d5dd4 < 40) {
            return;
        }
        if (DAT_004ea3f8 + x == DAT_004ea3e0.left && DAT_004ea3f4 + y == DAT_004ea3e0.top) {
            return;
        }
        if (DAT_004ea3e0.left != -1 && DAT_004ea3e0.right != -1) {
            DAT_0044e0f8->vtbl->blt(DAT_0044e0f8, &DAT_004ea3e0, DAT_004d5dd8, &DAT_004ea400,
                                    0x1000000, 0);
        }
    }
    DAT_004d5dd4 = GetTickCount();
    DAT_004ea3e0.left = DAT_004ea3f8 + x;
    DAT_004ea3e0.top = DAT_004ea3f4 + y;
    DAT_004ea3e0.right = DAT_004ea3d8 + x + DAT_004ea3f8;
    DAT_004ea3e0.bottom = DAT_004ea3f0 + y + DAT_004ea3f4;
    DAT_004ea400.left = 0;
    DAT_004ea400.top = 0;
    DAT_004ea400.right = DAT_004ea3e0.right - DAT_004ea3e0.left;
    DAT_004ea400.bottom = DAT_004ea3e0.bottom - DAT_004ea3e0.top;
    if (DAT_004ea3e0.left < 0) {
        DAT_004ea400.left = -DAT_004ea3e0.left;
        DAT_004ea3e0.left = 0;
    }
    if (DAT_004ea3e0.top < 0) {
        DAT_004ea400.top = -DAT_004ea3e0.top;
        DAT_004ea3e0.top = 0;
    }
    if (DAT_004ea3e0.right > 640) {
        DAT_004ea400.right += 640 - DAT_004ea3e0.right;
        DAT_004ea3e0.right = 640;
    }
    if (DAT_004ea3e0.bottom > 480) {
        DAT_004ea400.bottom += 480 - DAT_004ea3e0.bottom;
        DAT_004ea3e0.bottom = 480;
    }
    if (!to_back_buffer) {
        DAT_004d5dd8->vtbl->blt(DAT_004d5dd8, &DAT_004ea400, DAT_0044e0f8, &DAT_004ea3e0,
                                0x1000000, 0);
        DAT_0044e0f8->vtbl->blt(DAT_0044e0f8, &DAT_004ea3e0, DAT_004d5ddc, &DAT_004ea400,
                                0x1008000, 0);
    } else {
        DAT_004d5dd8->vtbl->blt(DAT_004d5dd8, &DAT_004ea400, DAT_0044e0fc, &DAT_004ea3e0,
                                0x1000000, 0);
        DAT_0044e0fc->vtbl->blt(DAT_0044e0fc, &DAT_004ea3e0, DAT_004d5ddc, &DAT_004ea400,
                                0x1008000, 0);
    }
}
