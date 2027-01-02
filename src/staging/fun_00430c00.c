/*
 * <windows.h> and per-pointer typedefs are deliberately left out: either one
 * makes the compiler swap the registers holding the library handle and the
 * GetProcAddress pointer.
 */
#include "hexplore_types.h"

typedef int (__stdcall* Fun00430c00Proc)();

extern __declspec(dllimport) HINSTANCE __stdcall LoadLibraryA(LPCSTR name);
extern __declspec(dllimport) Fun00430c00Proc __stdcall GetProcAddress(HINSTANCE module, LPCSTR name);

extern Fun00430c00Proc DAT_004e6bb4;
extern Fun00430c00Proc DAT_004e6bb8;
extern Fun00430c00Proc DAT_004e6bbc;

// @sym __imp__LoadLibraryA@4 0x00595314
// @sym __imp__GetProcAddress@8 0x005952b8

/* Behaves like the C runtime late-bound MessageBoxA helper. */
// @hexplore 0x00430c00
// src: CRT_LIB crtmbox.obj::___crtMessageBoxA
int __cdecl crt_message_box_a(LPCSTR text, LPCSTR caption, u32 type)
{
    void* parent = 0;

    if (DAT_004e6bb4 == 0) {
        HINSTANCE library = LoadLibraryA("user32.dll");

        if (library == 0 ||
            (DAT_004e6bb4 = GetProcAddress(library, "MessageBoxA")) == 0) {
            return 0;
        }
        DAT_004e6bb8 = GetProcAddress(library, "GetActiveWindow");
        DAT_004e6bbc = GetProcAddress(library, "GetLastActivePopup");
    }
    if (DAT_004e6bb8 != 0) {
        parent = ((void* (__stdcall*)(void))DAT_004e6bb8)();
    }
    if (parent != 0 && DAT_004e6bbc != 0) {
        parent = ((void* (__stdcall*)(void*))DAT_004e6bbc)(parent);
    }
    return ((int (__stdcall*)(void*, LPCSTR, LPCSTR, u32))DAT_004e6bb4)(parent, text, caption, type);
}
