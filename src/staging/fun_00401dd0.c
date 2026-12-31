#include "hexplore_types.h"

typedef struct Resource_00401dd0 {
    u8 unknown_00[0x20];
    s32 table_offset;
} Resource_00401dd0;

typedef struct Record_00401dd0 {
    s32 unknown_00;
    s32 count;
} Record_00401dd0;

typedef struct Object_00401dd0 {
    u8 unknown_00[0x78];
    s32 resource_index;
    s32 record_index;
    s32 result;
} Object_00401dd0;

extern Resource_00401dd0 **DAT_004ddf10;
extern s32 FUN_00415d00(s32 limit);

// @hexplore 0x00401dd0
// src: EXE 0x00401dd0
void FUN_00401dd0(Object_00401dd0 *object)
{
    if (DAT_004ddf10 != 0) {
        u8 *base = (u8 *)DAT_004ddf10[object->resource_index];
        s32 *offsets = (s32 *)(base + ((Resource_00401dd0 *)base)->table_offset);
        Record_00401dd0 *record = (Record_00401dd0 *)(base + offsets[object->record_index]);
        if (record != 0) {
            object->result = FUN_00415d00(record->count - 1);
        }
    }
}
