#include "hexplore_types.h"

typedef struct Wide_00430f30 {
    u32 low;
    u32 middle;
    u32 high;
} Wide_00430f30;

extern s32 FUN_00430f00(u32 a, u32 b, u32 *out_sum);

// @hexplore 0x00430f30
// src: CRT_LIB mantold.obj::___add_12
void crt_add_12(Wide_00430f30 *sum, const Wide_00430f30 *addend)
{
    if (FUN_00430f00(sum->low, addend->low, &sum->low)) {
        if (FUN_00430f00(sum->middle, 1, &sum->middle)) {
            sum->high++;
        }
    }
    if (FUN_00430f00(sum->middle, addend->middle, &sum->middle)) {
        sum->high++;
    }
    FUN_00430f00(sum->high, addend->high, &sum->high);
}
