#include "hexplore_types.h"

struct Fun00411470Resource {
    u8 reserved_00[0x20];
    s32 table_offset;
};

struct Fun00411470Frame {
    s32 reserved_00;
    s32 x;
    s32 y;
    s32 z;
    s32 value;
    u8 reserved_14[8];
};

struct Fun00411470Record {
    u32 flags;
    s32 count;
    s32 reserved_08;
    struct Fun00411470Frame frames[1];
};

struct Fun00411470Object {
    u8 reserved_00[0xdc];
    struct Fun00411470Resource **resources;
};

struct Fun00411470Entry {
    u8 reserved_00[4];
    s32 value;
    u8 reserved_08[0x0a];
    s16 x;
    s16 y;
    s16 z;
    u8 resource_index;
    u8 reserved_19;
    u8 record_index;
    u8 frame;
};

extern s32 FUN_00415d00(s32 limit);

// @hexplore 0x00411470
// src: EXE 0x00411470
void FUN_00411470(struct Fun00411470Object *object, struct Fun00411470Entry *entry)
{
    u8 *base = (u8 *)object->resources[entry->resource_index];
    s32 *offsets = (s32 *)(base + ((struct Fun00411470Resource *)base)->table_offset);
    struct Fun00411470Record *record =
        (struct Fun00411470Record *)(base + offsets[entry->record_index]);

    if (record != 0) {
        entry->frame = (u8)FUN_00415d00(record->count - 1);
        if (record->flags & 2) {
            struct Fun00411470Frame *frame = &record->frames[entry->frame];
            entry->x = (s16)frame->x;
            entry->y = (s16)frame->y;
            entry->z = (s16)frame->z;
            entry->value = frame->value;
        } else {
            struct Fun00411470Frame *frame = record->frames;
            s32 i;

            entry->x = 0;
            entry->y = 0;
            entry->z = 0;
            for (i = 0; i < entry->frame; i++) {
                entry->x += (s16)frame->x;
                entry->y += (s16)frame->y;
                entry->z += (s16)frame->z;
                entry->value = frame->value;
                frame++;
            }
        }
    }
}
