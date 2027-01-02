#include <windows.h>

#include "hexplore_types.h"

extern u32 DAT_004e6158;
extern u32 DAT_004e615c;
extern u32 DAT_004e6160;
extern u32 DAT_004e6164;
extern u32 DAT_004e61a0;
extern u8* DAT_0058c684;

extern void FUN_0042ebd0(void);
extern void FUN_0042e5a0(void);
extern void FUN_0042ef40(void);
extern u32 FUN_0042f4a0(void);
extern void FUN_0042b180(s32 code);
extern void FUN_0042f220(void);
extern void FUN_0042f140(void);
extern void FUN_0042b150(void);
extern s32 FUN_0042f0e0(u32 ch);
extern s32 __stdcall FUN_004067d0(HINSTANCE hInst, HINSTANCE hPrev, LPSTR lpCmdLine, s32 nCmdShow);
extern s32 FUN_0042ef50(u32 code, LPEXCEPTION_POINTERS info);
extern void FUN_0042b1a0(s32 code);

// @sym __except_list 0x00000000
// @sym __except_handler3 0x0042b298
// @sym _FUN_004067d0@16 0x004067d0
// @sym __imp__GetVersion@0 0x005952bc
// @sym __imp__GetCommandLineA@0 0x005952cc
// @sym __imp__GetStartupInfoA@4 0x005952c4
// @sym __imp__GetModuleHandleA@4 0x005952c8
// @hexplore 0x0042bde0
// src: CRT_LIB wincrt0.obj::_WinMainCRTStartup
void crt_winmain_startup(void)
{
    s32 mainret;
    u8* lpszCommandLine;
    STARTUPINFOA StartupInfo;

    DAT_004e6158 = GetVersion();
    DAT_004e6164 = (DAT_004e6158 >> 8) & 0xff;
    DAT_004e6160 = DAT_004e6158 & 0xff;
    DAT_004e615c = (DAT_004e6160 << 8) + DAT_004e6164;
    DAT_004e6158 >>= 16;

    FUN_0042ebd0();

    __try {
        FUN_0042e5a0();
        FUN_0042ef40();

        DAT_0058c684 = (u8*)GetCommandLineA();
        DAT_004e61a0 = FUN_0042f4a0();
        if (DAT_004e61a0 == 0 || DAT_0058c684 == 0) {
            FUN_0042b180(-1);
        }

        FUN_0042f220();
        FUN_0042f140();
        FUN_0042b150();

        lpszCommandLine = DAT_0058c684;

        if (*lpszCommandLine == '\"') {
            while (*++lpszCommandLine != '\"' && *lpszCommandLine) {
                if (FUN_0042f0e0(*lpszCommandLine)) {
                    lpszCommandLine++;
                }
            }
            if (*lpszCommandLine == '\"') {
                lpszCommandLine++;
            }
        } else {
            while (*lpszCommandLine > ' ') {
                lpszCommandLine++;
            }
        }

        while (*lpszCommandLine && *lpszCommandLine <= ' ') {
            lpszCommandLine++;
        }

        StartupInfo.dwFlags = 0;
        GetStartupInfoA(&StartupInfo);

        mainret = FUN_004067d0(
            GetModuleHandleA(NULL),
            NULL,
            (LPSTR)lpszCommandLine,
            StartupInfo.dwFlags & STARTF_USESHOWWINDOW ? StartupInfo.wShowWindow : SW_SHOWDEFAULT
        );

        FUN_0042b180(mainret);
    } __except (FUN_0042ef50(GetExceptionCode(), GetExceptionInformation())) {
        FUN_0042b1a0(GetExceptionCode());
    }
}
