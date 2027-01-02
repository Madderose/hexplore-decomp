#include "hexplore_types.h"
#include <string.h>

extern void *FUN_00416850(void);
extern void FUN_004168b0(void);
extern void FUN_004169a0(void);
extern void FUN_004169e0(s32 flag);
extern s32 FUN_0042b370(char *dst, const char *fmt, ...);
extern void FUN_0042b180(s32 code);
extern char DAT_0044e1b0[];
extern HWND DAT_005730e0;

// @sym __imp__MessageBoxA@16 0x0059536c
extern __declspec(dllimport) s32 __stdcall MessageBoxA(HWND hWnd, LPCSTR lpText, LPCSTR lpCaption, u32 uType);

// @hexplore 0x00416a20
// src: EXE 0x00416a20
void platform_fatal_error_box(s32 error_code, const char *text)
{
    char caption[256];
    void *surface;

    surface = FUN_00416850();
    memset(surface, 0, 640 * 480);
    FUN_004168b0();
    FUN_004169a0();
    FUN_004169e0(1);
    FUN_0042b370(caption, DAT_0044e1b0, error_code);
    MessageBoxA(DAT_005730e0, text, caption, 0);
    FUN_0042b180(-1);
}
