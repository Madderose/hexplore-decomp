#include "hexplore_types.h"

typedef struct Fun00417b50Entry {
    u32 flags;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    u32 field_14;
    u32 state;
    u8 unknown_01c[0x2c];
    u32 field_48;
    u32 field_4c;
    s16 field_50;
    s16 field_52;
    u8 unknown_054[2];
    s16 bonus_1;
    s16 applied_1;
    s16 bonus_2;
    s16 applied_2;
    s16 bonus_0;
    s16 applied_0;
    s16 bonus_3;
    s16 applied_3;
    s16 bonus_4;
    s16 applied_4;
    u8 unknown_06a[0xa];
    s16 total;
    u8 unknown_076[2];
    s16 field_78;
    s16 field_7a;
    s16 field_7c;
    s16 field_7e;
    u8 field_80;
    u8 unknown_081[2];
    u8 field_83;
    u8 field_84;
    u8 unknown_085[3];
} Fun00417b50Entry;

typedef struct Fun00417b50Record {
    s32 key;
    u8 unknown_004[0x10];
} Fun00417b50Record;

typedef struct Fun00417b50Owner {
    u8 unknown_000[0x48];
    Fun00417b50Record* records;
    s32 record_count;
    Fun00417b50Entry* entries;
} Fun00417b50Owner;

typedef struct Fun00417b50Event {
    u8 unknown_000[0x14];
    Fun00417b50Owner* owner;
    s32 type;
    s32 index;
    s32 command;
    s32 value;
} Fun00417b50Event;

extern void FUN_004239d0(Fun00417b50Owner* owner, s32 kind, u32 id, u32 slot);
extern void FUN_00423a50(Fun00417b50Owner* owner, s32 kind, u32 id, s32 slot);

// @hexplore 0x00417b50
// src: EXE 0x00417b50
void FUN_00417b50(Fun00417b50Event* event)
{
    Fun00417b50Owner* owner;
    Fun00417b50Entry* entry;
    Fun00417b50Record* record;
    s32 value;
    s32 group;
    s32 i;

    if (event->type == 4) {
        owner = event->owner;
        entry = &owner->entries[event->index];
        switch (event->command) {
        case 1:
            entry->field_52 = (s16)event->value;
            break;
        case 2:
            entry->bonus_1 = (s16)event->value;
            if (entry->state & 2) {
                entry->total -= entry->applied_1;
            }
            entry->state &= ~2;
            break;
        case 3:
            entry->bonus_2 = (s16)event->value;
            if (entry->state & 4) {
                entry->total -= entry->applied_2;
            }
            entry->state &= ~4;
            break;
        case 4:
            entry->bonus_0 = (s16)event->value;
            if (entry->state & 1) {
                entry->total -= entry->applied_0;
            }
            entry->state &= ~1;
            break;
        case 5:
            entry->bonus_4 = (s16)event->value;
            if (entry->state & 0x10) {
                entry->total -= entry->applied_4;
            }
            entry->state &= ~0x10;
            break;
        case 6:
            entry->bonus_3 = (s16)event->value;
            if (entry->state & 8) {
                entry->total -= entry->applied_3;
            }
            entry->state &= ~8;
            break;
        case 7:
            entry->field_50 = (s16)event->value;
            break;
        case 8:
            entry->field_04 = event->value;
            break;
        case 9:
            entry->field_10 = event->value;
            break;
        case 10:
            entry->field_14 = event->value;
            break;
        case 11:
            entry->field_0c = event->value;
            break;
        case 12:
            if (entry->flags & 1) {
                FUN_004239d0(owner, 2, entry->field_08, entry->field_83);
                FUN_00423a50(owner, 2, entry->field_08, event->value);
            }
            entry->field_83 = (u8)event->value;
            break;
        case 13:
            if (entry->flags & 2) {
                FUN_004239d0(owner, 2, entry->field_08, entry->field_84);
                FUN_00423a50(owner, 2, entry->field_08, event->value);
            }
            entry->field_84 = (u8)event->value;
            break;
        case 14:
            value = event->value;
            group = value / 100;
            value -= group * 100;
            record = owner->records;
            for (i = 0; i < owner->record_count; record++, i++) {
                if ((record->key >> 8) == group) {
                    i += value;
                    break;
                }
            }
            entry->field_80 = (u8)i;
            entry->field_78 = 0;
            entry->field_7a = 0;
            entry->field_7c = 0;
            entry->field_7e = 0;
            entry->field_48 = 0;
            entry->field_4c = 0x80000000;
            break;
        }
    }
}
