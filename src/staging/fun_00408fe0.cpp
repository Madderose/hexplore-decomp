#include "hexplore_types.h"

struct Fun00408fe0Node {
    u32 offset;
    u32 field_04;
};

extern "C" s32 DAT_004400bc;
extern "C" s32 DAT_004400b4;
extern "C" u8 DAT_004f30d0[];
extern "C" struct Fun00408fe0Node DAT_00577298;
extern "C" u32 DAT_005772a0[200];
extern "C" u16 DAT_00577b36;

static inline void wrap_buffer_offset(u32& offset)
{
    offset &= 0x7ffff;
}

// Compiled as C++ (extern "C") so MSVC 4.1 /O2 /G5 matches the prologue
// stack slot, alignment nop, and loop scheduling with wrap_buffer_offset.
// @hexplore 0x00408fe0
// src: EXE 0x00408fe0
extern "C" void FUN_00408fe0(void)
{
    if (DAT_004400bc != 0) {
        struct Fun00408fe0Node* node = &DAT_00577298;
        s32 idx = DAT_004400b4 - 1;
        if (idx < 0) {
            idx = 199;
        }
        u32* table_ptr = &DAT_005772a0[idx];
        u16* src = &DAT_00577b36;
        for (s32 i = 0; i < 700; i++) {
            u32 offset = node->offset + *table_ptr;
            wrap_buffer_offset(offset);
            node--;
            *(u16*)(DAT_004f30d0 + offset) = *src;
            src--;
            idx--;
            if (idx < 0) {
                idx = 199;
            }
            table_ptr = &DAT_005772a0[idx];
        }
    }
}
