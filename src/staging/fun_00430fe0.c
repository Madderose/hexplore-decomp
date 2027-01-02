#include "hexplore_types.h"

struct Fun00430fe0Value {
    u32 low;
    u32 middle;
    u32 high;
};

// @hexplore 0x00430fe0
// src: CRT_LIB mantold.obj::___shr_12
void crt_shr_12(struct Fun00430fe0Value* value)
{
    u32 carry_middle = (value->high & 1) ? 0x80000000 : 0;
    u32 carry_low = (value->middle & 1) ? 0x80000000 : 0;

    value->high >>= 1;
    value->middle = (value->middle >> 1) | carry_middle;
    value->low = (value->low >> 1) | carry_low;
}
