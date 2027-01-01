#include "hexplore_types.h"

typedef struct Fun004127b0Object {
    u8 unknown_000[0x3c4];
    s32 message_id;
    u8 style;
    u8 visible;
} Fun004127b0Object;

typedef struct Fun004127b0Info {
    s32 first;
    s32 second;
    s32 third;
} Fun004127b0Info;

extern s32 DAT_00574a18;
extern s32 DAT_00574a20;
extern s32 DAT_00573a00;
extern s32 DAT_00573a08;
extern s32 DAT_0044c4f0;
extern s32 DAT_0044c4f4;
extern s32 DAT_00575a64;

extern void FUN_004160a0(s32 handle, s32 id, Fun004127b0Info *info);
extern void FUN_004169f0(s32 code);
extern void FUN_00416160(s32 *table, s32 first, s32 *out_count);

// @hexplore 0x004127b0
// src: EXE 0x004127b0
void FUN_004127b0(const Fun004127b0Object *object)
{
    Fun004127b0Info info;

    if (object->visible == 0) {
        DAT_00574a20 = 0;
        return;
    }
    FUN_004160a0(DAT_00574a18, object->message_id, &info);
    if (info.first == 0) {
        FUN_004169f0(6);
    }
    if (object->style == 0) {
        FUN_00416160(&DAT_00573a00, info.first, &DAT_00574a20);
        DAT_0044c4f4 = 100;
        DAT_0044c4f0 = DAT_00573a08;
        DAT_00575a64 = 0;
    } else if (object->style == 1) {
        FUN_00416160(&DAT_00573a00, info.first, &DAT_00574a20);
        DAT_0044c4f4 = 200;
        DAT_0044c4f0 = DAT_00573a08;
        DAT_00575a64 = 2;
    } else if (object->style == 2) {
        FUN_00416160(&DAT_00573a00, info.first, &DAT_00574a20);
        DAT_0044c4f4 = 100;
        DAT_0044c4f0 = DAT_00573a08;
        DAT_00575a64 = 0;
    } else if (object->style == 3) {
        FUN_00416160(&DAT_00573a00, info.first, &DAT_00574a20);
        DAT_0044c4f4 = 250;
        DAT_0044c4f0 = DAT_00573a08;
        DAT_00575a64 = 1;
    }
}
