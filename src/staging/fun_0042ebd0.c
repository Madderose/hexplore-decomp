#include "hexplore_types.h"

extern HANDLE DAT_0058c574;

// @sym __imp__HeapCreate@12 0x005952b4
__declspec(dllimport) HANDLE __stdcall HeapCreate(DWORD options, u32 initial_size, u32 maximum_size);

// @hexplore 0x0042ebd0
// src: CRT_LIB heapinit.obj::__heap_init
void crt_heap_init(void)
{
    DAT_0058c574 = HeapCreate(1, 0x1000, 0);
}
