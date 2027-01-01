#include "hexplore_types.h"

struct Fun00417680Entry {
    s16 field_00;
    s16 field_02;
    s16 field_04;
    s16 field_06;
    s16 field_08;
    s16 field_0a;
    s16 field_0c;
    s16 field_0e;
    s16 field_10;
};

struct Fun00417680Node {
    u8 reserved_00[0x04];
    s32 field_04;
    void *field_08;
    s32 field_0c;
    s32 field_10;
    void *field_14;
    s32 field_18;
    s32 field_1c;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2c;
    s32 field_30;
};

struct Fun00417680Entity {
    u8 data[0x108];
};

struct Fun00417680Target {
    u8 reserved_00[0x34];
    struct Fun00417680Entry *entries;
};

struct Fun00417680Source {
    u32 flags;
    u32 field_04;
    s32 field_08;
    u8 reserved_0c[0x10];
    s32 field_1c;
    u8 reserved_20[0x10];
    s32 count;
    s32 start_index;
    u8 reserved_38[0x04];
    s32 field_3c;
    s32 field_40;
    u8 reserved_44[0x3d];
    u8 field_81;
    u8 field_82;
    u8 field_83;
    u8 field_84;
};

extern s32 DAT_004e5dac;
extern struct Fun00417680Entity DAT_004dbd00[];

extern s32 FUN_00416d70(void);
extern void FUN_004239d0(struct Fun00417680Target *target, s32 p1, s32 p2, s32 p3);
extern void FUN_00423a50(struct Fun00417680Target *target, s32 p1, s32 p2, s32 p3);
extern void FUN_0040a680(struct Fun00417680Target *target, s32 p1, s32 p2,
                         s32 *p3, s32 p4, s32 p5, s32 p6);
extern struct Fun00417680Node *FUN_0040e9b0(void);

// @hexplore 0x00417680
// src: EXE 0x00417680
void FUN_00417680(struct Fun00417680Target *target, struct Fun00417680Source *source)
{
    struct Fun00417680Entry *entry;
    u32 count;

    if (source->flags == 0) {
        return;
    }
    if ((source->flags & 1) && (source->field_04 & 1)) {
        return;
    }
    source->flags &= ~1U;
    source->flags |= 6U;
    source->field_1c = FUN_00416d70();
    FUN_004239d0(target, 2, source->field_08, source->field_83);
    FUN_00423a50(target, 2, source->field_08, source->field_84);
    if (source->field_40 != -1) {
        FUN_0040a680(target, DAT_004e5dac, source->field_40,
                     &source->field_3c, source->field_81, source->field_82, 2);
    }
    count = (u32)source->count;
    entry = &target->entries[source->start_index];
    while (count != 0) {
        struct Fun00417680Node *node = FUN_0040e9b0();
        node->field_04 = entry->field_00;
        node->field_08 = target;
        node->field_0c = 4;
        node->field_10 = source->field_08;
        node->field_14 = &DAT_004dbd00[entry->field_02];
        node->field_18 = entry->field_04;
        node->field_1c = entry->field_06;
        node->field_20 = entry->field_08;
        node->field_24 = entry->field_0a;
        node->field_28 = entry->field_0c;
        node->field_2c = entry->field_0e;
        node->field_30 = entry->field_10;
        entry++;
        count--;
    }
}
