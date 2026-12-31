#include "hexplore_types.h"

struct Fun00421580Entry {
    s32 field_00;
    s32 field_04;
    s32 field_08;
    s32 field_0c;
    s32 field_10;
    s32 field_14;
};

struct Fun00421580Queue {
    struct Fun00421580Entry* entries;
    s32 count;
    s32 capacity;
};

extern struct Fun00421580Queue DAT_004d5de0[];

// @hexplore 0x00421580
// src: EXE 0x00421580
void FUN_00421580(s32 index, s32 value_00, s32 value_04, s32 value_08,
                  s32 value_0c, s32 value_14)
{
    if (index < 4 && DAT_004d5de0[index].capacity > DAT_004d5de0[index].count) {
        DAT_004d5de0[index].entries[DAT_004d5de0[index].count].field_00 = value_00;
        DAT_004d5de0[index].entries[DAT_004d5de0[index].count].field_04 = value_04;
        DAT_004d5de0[index].entries[DAT_004d5de0[index].count].field_08 = value_08;
        DAT_004d5de0[index].entries[DAT_004d5de0[index].count].field_0c = value_0c;
        DAT_004d5de0[index].entries[DAT_004d5de0[index].count].field_10 = 1;
        DAT_004d5de0[index].entries[DAT_004d5de0[index].count].field_14 = value_14;
        DAT_004d5de0[index].count++;
    }
}
