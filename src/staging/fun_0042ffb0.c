#include "hexplore_types.h"

struct Fun0042ffb0Ld12 {
    u8 ld12[12];
};

extern u32 FUN_00431110(struct Fun0042ffb0Ld12* ld12, const char** end_ptr, const char* str,
                        s32 mult12, s32 scale, s32 decpt, s32 implicit_exp);
extern s32 FUN_0042ff70(struct Fun0042ffb0Ld12* ld12, void* out_value);

/* Shaped like the C runtime string to double conversion. */
// @hexplore 0x0042ffb0
// src: CRT_LIB intrncvt.obj::__atodbl
s32 crt_atodbl(void* out_value, const char* str)
{
    const char* end_ptr;
    struct Fun0042ffb0Ld12 ld12;

    FUN_00431110(&ld12, &end_ptr, str, 0, 0, 0, 0);
    return FUN_0042ff70(&ld12, out_value);
}
