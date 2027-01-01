#include "hexplore_types.h"

/* Record of 0x3d0 bytes held in the table at 0x0044e400. */
typedef struct {
    s32 flags;
    s32 field004;
    s32 id;
    u8 pad00c[0x1b8 - 0x00c];
    s32 shown_id;
    u8 pad1bc[0x1d4 - 0x1bc];
    s32 sound;
    s32 field1d8;
    s32 kind;
    u8 pad1e0[0x1f4 - 0x1e0];
    s32 x;
    s32 y;
    u8 pad1fc[0x2b0 - 0x1fc];
    s32 tile_x;
    s32 tile_y;
    u8 pad2b8[0x358 - 0x2b8];
    u32 *link;
    u8 pad35c[0x3bc - 0x35c];
    s32 field3bc;
    u8 pad3c0[0x3d0 - 0x3c0];
} Fun0041d9f0Record;

typedef struct {
    u8 pad00[0x10];
    s32 first;
    u8 pad14[0x1c - 0x14];
    s32 second;
    s32 mode;
} Fun0041d9f0Request;

extern Fun0041d9f0Record DAT_0044e400[];
extern s32 DAT_004e5fe4;
extern void FUN_00418490(Fun0041d9f0Record *record);
extern void FUN_00422970(s32 sound);
extern s32 FUN_00419900(s32 kind, s32 code, s32 value);
extern void FUN_00419990(s32 id, s32 code, s32 value);

static __inline void Fun0041d9f0Release(Fun0041d9f0Record *record)
{
    FUN_00418490(record);
    record->flags = 1;
    record->field3bc = 0;
    if (record->link != 0) {
        *record->link &= ~2;
    }
    record->link = 0;
    if (record->sound != -1) {
        FUN_00422970(record->sound);
    }
}

// @hexplore 0x0041d9f0
// src: EXE 0x0041d9f0
void FUN_0041d9f0(Fun0041d9f0Request *request)
{
    Fun0041d9f0Record *first = &DAT_0044e400[request->first];
    Fun0041d9f0Record *second = &DAT_0044e400[request->second];
    Fun0041d9f0Record swap;
    s32 found;
    s32 held;

    if (request->mode == 0) {
        Fun0041d9f0Release(first);
    }
    Fun0041d9f0Release(second);

    if (request->mode == 0) {
        held = first->id;
        first->id = second->id;
        second->id = held;
        second->shown_id = first->shown_id;
        held = first->x;
        first->x = second->x;
        second->x = held;
        held = first->y;
        first->y = second->y;
        second->y = held;
        second->tile_x = second->x >> 4;
        second->tile_y = second->y >> 4;
        first->tile_x = first->x >> 4;
        first->tile_y = first->y >> 4;
        swap = *second;
        *second = *first;
        *first = swap;
        FUN_00419990(first->id, 12, DAT_004e5fe4);
        return;
    }

    second->id = request->first;
    found = FUN_00419900(second->kind, 8, DAT_004e5fe4);
    if (found != -1) {
        second->shown_id = DAT_0044e400[found].id;
        second->flags |= 4;
    } else {
        second->shown_id = second->id;
    }
    *first = *second;
    second->flags = 0;
}
