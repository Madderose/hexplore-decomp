#include "hexplore_types.h"
#include <windows.h>

// @sym __imp__HeapAlloc@12 0x005952d0
extern HANDLE DAT_0058c574;
extern int DAT_004e6580;
extern int FUN_0042ebb0(size_t size);

/* MSVC 4.1 CRT calloc implementation. */
// @hexplore 0x00431c00
// src: CRT_LIB calloc.obj::_calloc
void* crt_calloc(size_t num, size_t size)
{
    void* pvReturn;

    size *= num;
    if (size == 0) {
        size = 1;
    }

    for (;;) {
        pvReturn = (size <= 0xffffffe0U)
            ? HeapAlloc(DAT_0058c574, HEAP_ZERO_MEMORY, size)
            : NULL;
        if (pvReturn || DAT_004e6580 == 0) {
            return pvReturn;
        }
        if (!FUN_0042ebb0(size)) {
            return NULL;
        }
    }
}
