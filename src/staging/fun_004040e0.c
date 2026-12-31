#include "hexplore_types.h"

struct Fun004040e0Record {
    s16 type;
    u8 reserved_02[0x06];
    s16 key;
    u8 reserved_0a[0x08];
};

struct Fun004040e0Container {
    u8 reserved_00[0x34];
    struct Fun004040e0Record* records;
};

struct Fun004040e0Entry {
    u8 reserved_00[0x74];
    struct Fun004040e0Container* container;
    u8 reserved_78[0xdc];
    s32 record_count;
    s32 record_group;
    u8 reserved_15c[0x07];
    u8 field_163;
};

/* The inline lookup with an out pointer reproduces the original register use. */
static __inline s32 find_record(const struct Fun004040e0Entry* entry,
                                struct Fun004040e0Record** out)
{
    s32 count = entry->record_count;
    struct Fun004040e0Record* record = &entry->container->records[entry->record_group];
    s32 found = 0;

    while (count != 0) {
        if (record->type == 0xe && entry->field_163 == record->key) {
            found = 1;
            break;
        }
        record++;
        count--;
    }
    *out = record;
    return found;
}

// @hexplore 0x004040e0
// src: EXE 0x004040e0
struct Fun004040e0Record* FUN_004040e0(const struct Fun004040e0Entry* entry)
{
    struct Fun004040e0Record* record;
    s32 found = find_record(entry, &record);

    return found == 1 ? record : 0;
}
