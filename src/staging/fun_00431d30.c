#include "hexplore_types.h"

typedef struct Fun00431d30Stream {
    u8* ptr;
    s32 cnt;
    u8* base;
    s32 flag;
    s32 file;
} Fun00431d30Stream;

extern s32 FUN_004304f0(s32 file, u8* buffer, s32 count);

// @hexplore 0x00431d30
// src: CRT_LIB fflush.obj::__flush
s32 crt_flush(Fun00431d30Stream* stream)
{
    Fun00431d30Stream* s;
    s32 status = 0;
    s32 count;

    s = stream;
    if ((s->flag & 3) == 2 && (s->flag & 0x108) != 0 &&
        (count = s->ptr - s->base) > 0) {
        if (FUN_004304f0(s->file, s->base, count) == count) {
            if (s->flag & 0x80) {
                s->flag &= ~2;
            }
        } else {
            s->flag |= 0x20;
            status = -1;
        }
    }

    s->ptr = s->base;
    s->cnt = 0;
    return status;
}
