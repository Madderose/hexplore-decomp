#include "hexplore_types.h"

extern HANDLE DAT_0058c574;

// @sym __imp__HeapFree@12 0x005952d8
__declspec(dllimport) BOOL __stdcall HeapFree(HANDLE heap, DWORD flags, void* mem);

// @hexplore 0x0042bb60
// src: CRT_LIB free.obj::_free
void crt_free(void* mem)
{
    if (mem != 0) {
        HeapFree(DAT_0058c574, 0, mem);
    }
}
