#include "hexplore_types.h"

struct Fun00422b00Record {
    u8 reserved_00[0x0d];
    u8 flags;
    u8 reserved_0e[0x02];
};

struct Fun00422b00Table {
    struct Fun00422b00Record* records;
    u32 record_count;
    u32 reserved_08;
    u32 reserved_0c;
};

extern s32 DAT_004d5e10;
extern struct Fun00422b00Table DAT_004eafc8[];

// @hexplore 0x00422b00
// src: EXE 0x00422b00
s32 FUN_00422b00(s32 table_index, u32 record_index)
{
    if (DAT_004d5e10 != 0 && table_index != -1) {
        if (DAT_004eafc8[table_index].record_count <= record_index) {
            return -1;
        }
        return (DAT_004eafc8[table_index].records[record_index].flags & 0x80) != 0;
    }
    return -1;
}
