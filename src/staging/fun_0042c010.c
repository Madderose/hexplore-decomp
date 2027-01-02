/* <stdio.h> is otherwise unused; MSVC 4.1 register allocation depends on it here. */
#include <stdio.h>
#include <windows.h>
#include "hexplore_types.h"

typedef HANDLE (WINAPI *GetCurrentHandleProc)(void);
typedef BOOL (WINAPI *GetProcessAffinityMaskProc)(HANDLE process, DWORD *process_mask,
                                                  DWORD *system_mask);
typedef DWORD (WINAPI *SetThreadAffinityMaskProc)(HANDLE thread, DWORD mask);

extern s32 FUN_0042bfc0(void);

// @sym __imp__GetModuleHandleA@4 0x005952c8
// @sym __imp__GetProcAddress@8 0x005952b8
// @hexplore 0x0042c010
// src: CRT_LIB testfdiv.obj::__ms_p5_mp_test_fdiv
s32 crt_ms_p5_mp_test_fdiv(void)
{
    DWORD system_mask;
    DWORD process_mask;
    HANDLE process;
    HMODULE kernel;
    SetThreadAffinityMaskProc set_thread_mask;
    GetCurrentHandleProc get_current_thread;
    GetCurrentHandleProc get_current_process;
    GetProcessAffinityMaskProc get_process_mask;
    DWORD restore_mask;
    DWORD mask;
    s32 found = 0;
    s32 cpu;

    if (FUN_0042bfc0()) {
        return 1;
    }
    kernel = GetModuleHandleA("KERNEL32");
    if (kernel == 0) {
        return 0;
    }
    get_process_mask = (GetProcessAffinityMaskProc)GetProcAddress(kernel, "GetProcessAffinityMask");
    if (get_process_mask == 0) {
        return 0;
    }
    get_current_process = (GetCurrentHandleProc)GetProcAddress(kernel, "GetCurrentProcess");
    if (get_current_process == 0) {
        return 0;
    }
    process = get_current_process();
    if (!get_process_mask(process, &process_mask, &system_mask)) {
        return 0;
    }
    if (system_mask == 1) {
        return 0;
    }
    set_thread_mask = (SetThreadAffinityMaskProc)GetProcAddress(kernel, "SetThreadAffinityMask");
    if (set_thread_mask == 0) {
        return 0;
    }
    get_current_thread = (GetCurrentHandleProc)GetProcAddress(kernel, "GetCurrentThread");
    if (get_current_thread == 0) {
        return 0;
    }
    for (cpu = 0; cpu < 32; cpu++) {
        mask = 1 << cpu;
        if (system_mask & mask) {
            set_thread_mask(get_current_thread(), mask);
            if (FUN_0042bfc0()) {
                found = 1;
                break;
            }
        }
    }
    if (!set_thread_mask(get_current_thread(), process_mask)) {
        if (!get_process_mask(process, &restore_mask, &system_mask)) {
            restore_mask = process_mask;
        }
        set_thread_mask(get_current_thread(), restore_mask);
    }
    return found;
}
