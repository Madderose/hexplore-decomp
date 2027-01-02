#include <windows.h>
#include "hexplore_types.h"

typedef void (__cdecl *Fun0042ef50Handler)(int);
typedef void (__cdecl *Fun0042ef50FpeHandler)(int, int);

typedef struct Fun0042ef50Action {
    u32 code;
    s32 signal;
    Fun0042ef50Handler handler;
} Fun0042ef50Action;

// @sym __imp__UnhandledExceptionFilter@4 0x00595298
// @sym _DAT_004e67a0 0x004e67a0
extern Fun0042ef50Action DAT_004e67a0[];
extern s32 DAT_004e6818;
extern s32 DAT_004e681c;
extern s32 DAT_004e6824;
extern void *DAT_004e6828;

extern Fun0042ef50Action *FUN_0042f0b0(u32 code);

/* Same shape as the CRT startup exception filter. */
// @hexplore 0x0042ef50
// src: CRT_LIB winxfltr.obj::__XcptFilter
s32 crt_xcpt_filter(u32 code, struct _EXCEPTION_POINTERS *info)
{
    Fun0042ef50Action *action;
    Fun0042ef50Handler handler;
    void *old_info;
    s32 old_fpe_code;
    s32 index;

    action = FUN_0042f0b0(code);
    if (action == NULL || action->handler == (Fun0042ef50Handler)0) {
        return UnhandledExceptionFilter(info);
    }
    if (action->handler == (Fun0042ef50Handler)5) {
        action->handler = (Fun0042ef50Handler)0;
        return 1;
    }
    if (action->handler == (Fun0042ef50Handler)1) {
        return -1;
    }
    handler = action->handler;
    old_info = DAT_004e6828;
    DAT_004e6828 = info;
    if (action->signal == 8) {
        for (index = DAT_004e6818; index < DAT_004e6818 + DAT_004e681c; index++) {
            DAT_004e67a0[index].handler = (Fun0042ef50Handler)0;
        }
        old_fpe_code = DAT_004e6824;
        if (action->code == 0xc000008e) {
            DAT_004e6824 = 0x83;
        } else if (action->code == 0xc0000090) {
            DAT_004e6824 = 0x81;
        } else if (action->code == 0xc0000091) {
            DAT_004e6824 = 0x84;
        } else if (action->code == 0xc0000093) {
            DAT_004e6824 = 0x85;
        } else if (action->code == 0xc000008d) {
            DAT_004e6824 = 0x82;
        } else if (action->code == 0xc000008f) {
            DAT_004e6824 = 0x86;
        } else if (action->code == 0xc0000092) {
            DAT_004e6824 = 0x8a;
        }
        ((Fun0042ef50FpeHandler)handler)(8, DAT_004e6824);
        DAT_004e6824 = old_fpe_code;
    } else {
        action->handler = (Fun0042ef50Handler)0;
        handler(action->signal);
    }
    DAT_004e6828 = old_info;
    return -1;
}
