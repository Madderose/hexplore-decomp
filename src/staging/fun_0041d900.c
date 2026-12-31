#include "hexplore_types.h"

typedef struct Fun0041d900Entry {
    u32 flags;
    s32 table_index;
    u8 unknown_08[0x10 - 0x08];
} Fun0041d900Entry;

typedef struct Fun0041d900Object {
    u8 unknown_00[0x2d8];
    Fun0041d900Entry entries[8];
    Fun0041d900Entry* selected;
} Fun0041d900Object;

typedef struct Fun0041d900TableItem {
    u32 flags;
    u8 unknown_04[0x3c - 0x04];
} Fun0041d900TableItem;

extern Fun0041d900TableItem DAT_004d70f4[];
extern s32 FUN_00425b30(Fun0041d900Object* object, Fun0041d900Entry* entry);

// @hexplore 0x0041d900
// src: EXE 0x0041d900
Fun0041d900Entry* FUN_0041d900(Fun0041d900Object* object)
{
    s32 index;
    Fun0041d900Entry* entry;

    entry = object->entries;
    for (index = 0; index < 8; index++) {
        if (entry->flags != 0) {
            u32 item_flags = DAT_004d70f4[entry->table_index].flags;

            if ((item_flags & 2) != 0 && (item_flags & 0x400) == 0) {
                if (FUN_00425b30(object, entry) != 0) {
                    object->selected = entry;
                    entry->flags |= 2;
                    break;
                }
            }
        }
        entry++;
    }

    return object->selected;
}
