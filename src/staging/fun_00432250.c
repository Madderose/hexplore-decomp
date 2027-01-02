#include "hexplore_types.h"

struct Fun00432250Stream {
    u8* ptr;
    s32 cnt;
    u8* base;
    s32 flag;
};

extern void FUN_0042bb60(void* mem);

// @hexplore 0x00432250
// src: CRT_LIB _freebuf.obj::__freebuf
void crt_freebuf(struct Fun00432250Stream* stream)
{
    if ((stream->flag & 0x83) != 0 && (stream->flag & 0x08) != 0) {
        FUN_0042bb60(stream->base);
        stream->ptr = 0;
        stream->flag &= ~0x408;
        stream->base = 0;
        stream->cnt = 0;
    }
}
