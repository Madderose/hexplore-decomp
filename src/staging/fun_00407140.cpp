#include <stdlib.h>
#include <string.h>

#include "hexplore_types.h"

struct Fun00407140Entry {
    s32 unknown_00;
    s32 value_04;
    s32 offset_x;
    s32 offset_y;
    s32 offset_z;
    s32 offset_w;
};

struct Fun00407140Table {
    s32 unknown_00;
    s32 entry_count;
    s32 unknown_08;
    s32 unknown_0c;
    s32 unknown_10;
    s32 entries_offset;
};

struct Fun00407140Data {
    u8 unknown_00[8];
    Fun00407140Table table;
};

struct Fun00407140Context {
    u8 unknown_00[8];
    s32 result;
};

extern "C" {

extern s32 FUN_00407280(Fun00407140Context* context, s32 x, s32 y, s32 z, s32 w,
                        Fun00407140Data* data, s32 value);

// @hexplore 0x00407140
// src: EXE 0x00407140
s32 FUN_00407140(Fun00407140Context* context, Fun00407140Data* data, s32 index,
                 s32 x, s32 y, s32 z, s32 w)
{
    Fun00407140Entry* entry;
    Fun00407140Table* table;

    if (data == 0) {
        return context->result;
    }
    table = &data->table;
    if (table->entry_count > index && index >= 0) {
        entry = (Fun00407140Entry*)((u8*)data + table->entries_offset) + index;
        if (entry == 0) {
            return context->result;
        }
        {
            s32 entry_x = entry->offset_x + x;
            s32 entry_y = entry->offset_y + y;
            s32 entry_z = entry->offset_z + z;
            s32 entry_w = entry->offset_w + w;

            context->result = FUN_00407280(context, entry_x, entry_y, entry_z, entry_w, data,
                                           entry->value_04);
        }
        return context->result;
    }
    return context->result;
}

}
