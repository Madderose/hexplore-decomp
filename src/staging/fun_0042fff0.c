#include "hexplore_types.h"

typedef struct Fun0042fff0Buffer {
    s32 field_00;
    s32 field_04;
    s32 field_08;
} Fun0042fff0Buffer;

extern void FUN_00431110(Fun0042fff0Buffer* out_buf, s32* out_value, void* src, s32 a, s32 b, s32 c, s32 d);
extern void FUN_0042ff90(Fun0042fff0Buffer* buf, void* dst);

// @hexplore 0x0042fff0
// src: CRT_LIB intrncvt.obj::__atoflt
void crt_atoflt(void* dst, void* src)
{
    Fun0042fff0Buffer buf;
    s32 value;

    FUN_00431110(&buf, &value, src, 0, 0, 0, 0);
    FUN_0042ff90(&buf, dst);
}
