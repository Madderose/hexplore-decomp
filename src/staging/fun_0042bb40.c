#include "hexplore_types.h"

extern HANDLE DAT_0058c574;

// @sym __imp__HeapAlloc@12 0x005952d0
__declspec(dllimport) void* __stdcall HeapAlloc(HANDLE heap, DWORD flags, u32 bytes);

// @hexplore 0x0042bb40
// src: CRT_LIB malloc.obj::__heap_alloc
void* crt_heap_alloc(u32 bytes)
{
    return HeapAlloc(DAT_0058c574, 0, bytes);
}
