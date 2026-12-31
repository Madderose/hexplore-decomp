#include "hexplore_types.h"

struct Fun0040ec30Entry {
    s32 field_00;
    u8 reserved_04[0x30];
};

extern struct Fun0040ec30Entry DAT_00446050[0x78];
extern struct Fun0040ec30Entry DAT_004478b0[0x78];

// @hexplore 0x0040ec30
// src: EXE 0x0040ec30
void FUN_0040ec30(void)
{
    struct Fun0040ec30Entry* entry_a = DAT_00446050;
    struct Fun0040ec30Entry* entry_b = DAT_004478b0;
    s32 i;
    for (i = 0; i < 0x78; i++) {
        entry_a->field_00 = 0;
        entry_b->field_00 = 0;
        entry_a++;
        entry_b++;
    }
}
