#include "hexplore_types.h"

struct Fun00410f70Entry {
    s32 id;
    s32 timestamp;
    s32 field_08;
    s32 field_0c;
    s32 handle;
    s16 field_14;
    s16 field_16;
    s16 field_18;
    s16 field_1a;
    s16 field_1c;
    s16 field_1e;
    s16 field_20;
    s16 field_22;
    u8 state;
    u8 field_25;
    u8 field_26;
    u8 field_27;
};

extern struct Fun00410f70Entry DAT_0044b120[60];
extern s32 FUN_00416d50(void);

// @hexplore 0x00410f70
// src: EXE 0x00410f70
struct Fun00410f70Entry* FUN_00410f70(s32 id, u8 flag, s32 a, s32 b, s32 c)
{
    struct Fun00410f70Entry* entry = DAT_0044b120;
    s32 i = 0;

    while (entry->state != 0) {
        entry++;
        i++;
        if (i >= 60) {
            return 0;
        }
    }

    entry->state = 2;
    entry->id = id;
    entry->field_25 = flag;
    entry->field_26 = 0;
    entry->field_14 = (s16)a;
    entry->field_16 = (s16)b;
    entry->field_18 = (s16)c;
    entry->field_1a = 0;
    entry->field_1c = 0;
    entry->field_1e = 0;
    entry->field_20 = 0;
    entry->field_22 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    entry->timestamp = FUN_00416d50();
    entry->handle = -1;
    return entry;
}
