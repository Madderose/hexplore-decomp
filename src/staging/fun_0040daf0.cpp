#include "hexplore_types.h"

struct Fun0040daf0Source {
    u8 field_00[0x14];
    s32 field_14;
};

struct Fun0040daf0Target {
    u8 field_00[0x1dc];
    s32 field_1dc;
    u8 field_1e0[0x14];
    s32 field_1f4;
    s32 field_1f8;
    u8 field_1fc[0xb4];
    s32 field_2b0;
    s32 field_2b4;
};

struct Fun0040daf0Entry {
    u8 field_00[0x04];
    s32 field_04;
    u8 field_08[0x04];
    u32 field_0c;
    u8 field_10[0x08];
    s32 field_18;
    s32 field_1c;
    s32 field_20;
    u8 field_24[0x20];
    s32 field_44;
    s32 field_48;
    s32 field_4c;
    u8 field_50[0x04];
    s32 field_54;
    s32 field_58;
    u8 field_5c[0x10];
};

extern "C" struct Fun0040daf0Entry DAT_004ddf18[300];

static inline void update_entry(
    struct Fun0040daf0Entry* entry,
    struct Fun0040daf0Source* src,
    struct Fun0040daf0Target* target
)
{
    if ((entry->field_0c & 0x80000000u) == 0) {
        entry->field_0c = (entry->field_0c & 0x03ffffffu) | 0x20000000u;
    }
    entry->field_04 = target->field_1dc;
    entry->field_4c = src->field_14;
    entry->field_18 = target->field_2b0;
    entry->field_1c = target->field_2b4;
    entry->field_44 = target->field_1f4;
    entry->field_48 = target->field_1f8;
    entry->field_54 = target->field_1f4;
    entry->field_58 = target->field_1f8;
}

// Compiled as C++ (extern "C") with static inline helper so MSVC 4.1 /O2 /G5
// matches the loop register allocation (ecx/edx/esi/edi).
// @hexplore 0x0040daf0
// src: EXE 0x0040daf0
extern "C" void FUN_0040daf0(struct Fun0040daf0Source* src, s32 target)
{
    struct Fun0040daf0Entry* entry;
    s32 count;

    for (entry = DAT_004ddf18, count = 0; count < 300; count++, entry++) {
        if (entry->field_20 - target == 0x1f4) {
            update_entry(entry, src, (struct Fun0040daf0Target*)target);
        }
    }
}
