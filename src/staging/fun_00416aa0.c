#include "hexplore_types.h"
#include <string.h>

extern void *FUN_00416850(void);
extern void FUN_004168b0(void);
extern void FUN_004169a0(void);
extern void FUN_004169e0(s32 flag);
extern void FUN_00412db0(s32 id, char *dst);
extern void FUN_0042b180(s32 code);
extern HWND DAT_005730e0;

// @sym __imp__MessageBoxA@16 0x0059536c
extern __declspec(dllimport) s32 __stdcall MessageBoxA(HWND hWnd, LPCSTR lpText, LPCSTR lpCaption, u32 uType);

// @hexplore 0x00416aa0
// src: EXE 0x00416aa0
void platform_fatal_cd_error_box(void)
{
    char text[256];
    void *surface;

    surface = FUN_00416850();
    memset(surface, 0, 640 * 480);
    FUN_004168b0();
    FUN_004169a0();
    FUN_004169e0(1);
    FUN_00412db0(0x4c3, text);
    MessageBoxA(DAT_005730e0, text, 0, 0);
    FUN_0042b180(-1);
}
