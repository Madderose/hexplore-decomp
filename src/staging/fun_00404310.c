#include "hexplore_types.h"

struct Fun00404310Entry {
    u8 reserved_00[0x04];
    s32 field_04;
    u8 reserved_08[0x04];
    s32 field_0c;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1c;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2c;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    u8 reserved_3c[0x04];
    s32 field_40;
    u8 reserved_44[0x0c];
    s32 field_50;
    u8 reserved_54[0x24];
    s32 field_78;
    u8 reserved_7c[0x04];
    s32 field_80;
    u8 reserved_84[0xe0];
};

struct Fun00404310Table {
    u8 reserved_00[0x6c];
    struct Fun00404310Entry *entries;
    s32 entry_count;
};

struct Fun00404310Message {
    u8 reserved_00[0x14];
    struct Fun00404310Table *table;
    s32 type;
    s32 index;
    u32 command;
    s32 value;
    s32 value2;
    s32 value3;
};

// @hexplore 0x00404310
// src: EXE 0x00404310
void FUN_00404310(struct Fun00404310Message *message)
{
    struct Fun00404310Table *table;
    struct Fun00404310Entry *entry;

    if (message->type != 7) {
        return;
    }
    table = message->table;
    if (message->index < table->entry_count) {
        entry = &table->entries[message->index];
        switch (message->command) {
        case 0:
            entry->field_2c = message->value;
            break;
        case 1:
            entry->field_04 = message->value;
            break;
        case 2:
            entry->field_78 = message->value;
            entry->field_80 = 0;
            break;
        case 3:
            entry->field_0c = message->value;
            break;
        case 4:
            entry->field_10 = message->value;
            break;
        case 5:
            entry->field_14 = message->value;
            break;
        case 6:
            entry->field_18 = message->value;
            entry->field_1c = message->value2;
            entry->field_20 = message->value3;
            break;
        case 7:
            entry->field_50 = entry->field_24 = message->value;
            break;
        case 8:
            entry->field_28 = message->value;
            break;
        case 9:
            entry->field_30 = message->value;
            break;
        case 10:
            entry->field_34 = message->value;
            break;
        case 11:
            entry->field_38 = message->value;
            break;
        case 12:
            entry->field_38 = message->value;
            break;
        case 13:
            entry->field_40 = message->value;
            break;
        }
    }
}
