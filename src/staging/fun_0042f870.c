#include "hexplore_types.h"

extern u32 FUN_0042f8d0(u16 hw_cw);
extern u16 FUN_0042f980(u32 abstract_cw);

static __inline u16 read_fpu_cw(void)
{
    u16 cw;
    // ORIGINAL-ASM: CRT _control87 reads x87 control word via wait+fnstcw (no C89 equivalent)
    __asm {
        fstcw cw
    }
    return cw;
}

static __inline void write_fpu_cw(u16 cw)
{
    // ORIGINAL-ASM: CRT _control87 writes x87 control word via fldcw (no C89 equivalent)
    __asm {
        fldcw cw
    }
}

// @hexplore 0x0042f870
// src: CRT_LIB ieee87.obj::__control87
u32 crt_control87(u32 new_ctrl, u32 mask)
{
    u32 old_abstract;
    u32 new_abstract;
    u16 hw_cw;

    hw_cw = read_fpu_cw();
    old_abstract = FUN_0042f8d0(hw_cw);
    new_abstract = (new_ctrl & mask) | (old_abstract & ~mask);
    hw_cw = FUN_0042f980(new_abstract);
    write_fpu_cw(hw_cw);
    return new_abstract;
}
