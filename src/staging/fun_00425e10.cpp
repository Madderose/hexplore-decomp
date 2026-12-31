#include "hexplore_types.h"

struct Fun00425e10Entry {
    u8 reserved_00[0x0c];
    u16 field_0c;
    u16 field_0e;
    u16 field_10;
    u8 reserved_12[0x02];

    s32 matches(s32 target_a, s32 target_b) const
    {
        return (u32)field_0e == (u32)target_a &&
               (u32)field_10 == (u32)target_b &&
               field_0c != 0xffff;
    }
};

struct Fun00425e10Container {
    u8 reserved_00[0x38];
    struct Fun00425e10Entry* entries;
    s32 entry_count;
};

extern "C" {

// @hexplore 0x00425e10
// src: EXE 0x00425e10
struct Fun00425e10Entry* FUN_00425e10(struct Fun00425e10Container* container, s32 value_a, s32 value_b)
{
    struct Fun00425e10Entry* entry = container->entries;
    s32 index;

    for (index = 0; index < container->entry_count; entry++, index++) {
        if (entry->matches(value_a, value_b)) {
            return entry;
        }
    }
    return 0;
}

}
