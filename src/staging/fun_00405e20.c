#include <windows.h>

#include "hexplore_types.h"

typedef struct Fun00405e20Draw Fun00405e20Draw;
typedef struct Fun00405e20Surface Fun00405e20Surface;
typedef struct Fun00405e20Clipper Fun00405e20Clipper;

/* DirectDraw surface description (108 bytes). */
typedef struct Fun00405e20SurfaceDesc {
    u32 size;
    u32 flags;
    u32 height;
    u32 width;
    u8 unused_10[0x58];
    u32 caps;
} Fun00405e20SurfaceDesc;

typedef struct Fun00405e20DrawVtbl {
    void* slot_00[4];
    s32 (__stdcall *CreateClipper)(Fun00405e20Draw* self, u32 flags,
                                   Fun00405e20Clipper** clipper, void* outer);
    void* slot_14;
    s32 (__stdcall *CreateSurface)(Fun00405e20Draw* self, Fun00405e20SurfaceDesc* desc,
                                   Fun00405e20Surface** surface, void* outer);
    void* slot_1c[13];
    s32 (__stdcall *SetCooperativeLevel)(Fun00405e20Draw* self, HWND window, u32 flags);
    s32 (__stdcall *SetDisplayMode)(Fun00405e20Draw* self, u32 width, u32 height, u32 depth);
} Fun00405e20DrawVtbl;

struct Fun00405e20Draw {
    Fun00405e20DrawVtbl* lpVtbl;
};

typedef struct Fun00405e20SurfaceVtbl {
    void* slot_00[28];
    s32 (__stdcall *SetClipper)(Fun00405e20Surface* self, Fun00405e20Clipper* clipper);
} Fun00405e20SurfaceVtbl;

struct Fun00405e20Surface {
    Fun00405e20SurfaceVtbl* lpVtbl;
};

typedef struct Fun00405e20ClipperVtbl {
    void* slot_00[8];
    s32 (__stdcall *SetHWnd)(Fun00405e20Clipper* self, u32 flags, HWND window);
} Fun00405e20ClipperVtbl;

struct Fun00405e20Clipper {
    Fun00405e20ClipperVtbl* lpVtbl;
};

extern WNDCLASSA DAT_00573500;
extern HWND DAT_005730e0;
extern Fun00405e20Draw* DAT_0044e0f4;
extern Fun00405e20Surface* DAT_0044e0f8;
extern Fun00405e20Surface* DAT_0044e0fc;
extern Fun00405e20Clipper* DAT_005734f0;

// @sym __imp__LoadIconA@8 0x005953b8
// @sym __imp__LoadCursorA@8 0x005953b0
// @sym __imp__RegisterClassA@4 0x005953bc
// @sym __imp__GetSystemMetrics@4 0x00595368
// @sym __imp__CreateWindowExA@48 0x00595364
// @sym __imp__ShowWindow@8 0x00595360
// @sym __imp__UpdateWindow@4 0x0059535c
// @sym __imp__DestroyWindow@4 0x00595358
// @sym _FUN_004060b0@16 0x004060b0
extern LRESULT __stdcall FUN_004060b0(HWND window, UINT message, WPARAM wparam, LPARAM lparam);
// @sym _FUN_0042af64@12 0x0042af64
extern s32 __stdcall FUN_0042af64(void* guid, Fun00405e20Draw** draw, void* outer);
extern void FUN_00405dc0(void);

// @hexplore 0x00405e20
// src: EXE 0x00405e20
s32 ddraw_init_window_and_display(HINSTANCE instance, s32 show_command)
{
    Fun00405e20SurfaceDesc back_desc;
    Fun00405e20SurfaceDesc primary_desc;

    DAT_00573500.style = CS_HREDRAW | CS_VREDRAW;
    DAT_00573500.lpfnWndProc = FUN_004060b0;
    DAT_00573500.cbClsExtra = 0;
    DAT_00573500.cbWndExtra = 0;
    DAT_00573500.hInstance = instance;
    DAT_00573500.hIcon = LoadIconA(instance, IDI_APPLICATION);
    DAT_00573500.hCursor = LoadCursorA(0, IDC_ARROW);
    DAT_00573500.hbrBackground = 0;
    DAT_00573500.lpszMenuName = "HEXPLORE";
    DAT_00573500.lpszClassName = "HEXPLORE";
    RegisterClassA(&DAT_00573500);

    DAT_005730e0 = CreateWindowExA(WS_EX_TOPMOST, "HEXPLORE", "HEXPLORE", WS_POPUP, 0, 0,
                                   GetSystemMetrics(SM_CXSCREEN),
                                   GetSystemMetrics(SM_CYSCREEN),
                                   0, 0, instance, 0);
    if (!DAT_005730e0) {
        return 0;
    }
    ShowWindow(DAT_005730e0, show_command);
    UpdateWindow(DAT_005730e0);

    if (FUN_0042af64(0, &DAT_0044e0f4, 0) == 0) {
        if (DAT_0044e0f4->lpVtbl->SetCooperativeLevel(DAT_0044e0f4, DAT_005730e0, 0x11) == 0) {
            if (DAT_0044e0f4->lpVtbl->SetDisplayMode(DAT_0044e0f4, 640, 480, 8) == 0) {
                primary_desc.size = sizeof(primary_desc);
                primary_desc.flags = 1;
                primary_desc.caps = 0x200;
                if (DAT_0044e0f4->lpVtbl->CreateSurface(DAT_0044e0f4, &primary_desc,
                                                        &DAT_0044e0f8, 0) == 0) {
                    back_desc.size = sizeof(back_desc);
                    back_desc.flags = 7;
                    back_desc.width = 640;
                    back_desc.height = 480;
                    back_desc.caps = 0x840;
                    if (DAT_0044e0f4->lpVtbl->CreateSurface(DAT_0044e0f4, &back_desc,
                                                            &DAT_0044e0fc, 0) == 0) {
                        if (DAT_0044e0f4->lpVtbl->CreateClipper(DAT_0044e0f4, 0,
                                                                &DAT_005734f0, 0) != 0) {
                            FUN_00405dc0();
                            DestroyWindow(DAT_005730e0);
                            return 0;
                        }
                        if (DAT_005734f0->lpVtbl->SetHWnd(DAT_005734f0, 0, DAT_005730e0) != 0) {
                            FUN_00405dc0();
                            DestroyWindow(DAT_005730e0);
                            return 0;
                        }
                        if (DAT_0044e0f8->lpVtbl->SetClipper(DAT_0044e0f8, DAT_005734f0) != 0) {
                            FUN_00405dc0();
                            DestroyWindow(DAT_005730e0);
                            return 0;
                        }
                        return 1;
                    }
                }
            }
        }
    }
    FUN_00405dc0();
    DestroyWindow(DAT_005730e0);
    return 0;
}
