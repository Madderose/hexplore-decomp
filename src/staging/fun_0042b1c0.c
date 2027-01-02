#include <windows.h>
#include "hexplore_types.h"

typedef void (*Fun0042b1c0Callback)(void);

extern s32 DAT_004e6190;
extern s32 DAT_004e6194;
extern char DAT_004e618c;
extern Fun0042b1c0Callback* DAT_0058c688;
extern Fun0042b1c0Callback* DAT_0058c68c;
extern Fun0042b1c0Callback DAT_00440014[];
extern Fun0042b1c0Callback DAT_0044001c[];
extern Fun0042b1c0Callback DAT_00440020[];
extern Fun0042b1c0Callback DAT_00440024[];

extern void FUN_0042b270(Fun0042b1c0Callback* begin, Fun0042b1c0Callback* end);

// @sym __imp__GetCurrentProcess@0 0x005952e4
// @sym __imp__TerminateProcess@8 0x005952dc
// @sym __imp__ExitProcess@4 0x005952e8

// @hexplore 0x0042b1c0
// src: CRT_LIB crt0dat.obj::_doexit
void crt_doexit(s32 code, s32 quick, s32 return_to_caller)
{
    if (DAT_004e6194 == 1) {
        TerminateProcess(GetCurrentProcess(), code);
    }
    DAT_004e6190 = 1;
    DAT_004e618c = (char)return_to_caller;
    if (!quick) {
        if (DAT_0058c68c) {
            Fun0042b1c0Callback* callback = DAT_0058c688;
            while (--callback >= DAT_0058c68c) {
                if (*callback) {
                    (**callback)();
                }
            }
        }
        FUN_0042b270(DAT_00440014, DAT_0044001c);
    }
    FUN_0042b270(DAT_00440020, DAT_00440024);
    if (!return_to_caller) {
        DAT_004e6194 = 1;
        ExitProcess(code);
    }
}
