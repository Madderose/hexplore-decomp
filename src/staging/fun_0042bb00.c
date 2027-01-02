#include "hexplore_types.h"

extern void* FUN_0042bb40(u32 bytes);
extern s32 FUN_0042ebb0(u32 bytes);

// @hexplore 0x0042bb00
// src: CRT_LIB malloc.obj::__nh_malloc
void* crt_nh_malloc(u32 bytes, s32 retry_on_failure)
{
    void* block;

    if (bytes > 0xffffffe0) {
        return 0;
    }
    if (bytes == 0) {
        bytes = 1;
    }
    for (;;) {
        block = FUN_0042bb40(bytes);
        if (block != 0 || retry_on_failure == 0) {
            return block;
        }
        if (FUN_0042ebb0(bytes) == 0) {
            return 0;
        }
    }
}
