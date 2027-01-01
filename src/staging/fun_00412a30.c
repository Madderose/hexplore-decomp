#include <string.h>
#include "hexplore_types.h"

typedef struct Fun00412a30Info {
    char* text;
    s32 second;
    s32 third;
} Fun00412a30Info;

typedef struct Fun00412a30Panel {
    s32 line_count;
    char lines[3][80];
} Fun00412a30Panel;

typedef struct Fun00412a30State {
    u8 unknown_00[0xfc];
    s32 extra_text_id;
} Fun00412a30State;

extern s32 DAT_00574a18;
extern s32 DAT_004e5db8;
extern s32 DAT_004e5dbc;
extern s32 DAT_004e5dc0;
extern s32 DAT_004e5dc4;
extern Fun00412a30Panel DAT_00575200;
extern u8 DAT_00573a00[];
extern s32 DAT_00573a08;
extern Fun00412a30State* DAT_004dbcf4;

extern void FUN_004160a0(s32 handle, s32 text_id, Fun00412a30Info* info);
extern s32 FUN_0042b370(char* dst, const char* format, ...);
extern void FUN_004165f0(u8* context, s32 mode, s32 handle, Fun00412a30Panel* panel,
                         s32 source, s32 value, s32 first, s32 second);

/* Builds the two-line counter panel, then draws it and an optional extra message. */
// @hexplore 0x00412a30
// src: EXE 0x00412a30
void FUN_00412a30(s32 value)
{
    Fun00412a30Info info;

    FUN_004160a0(DAT_00574a18, 0x1fe, &info);
    if (info.text == 0)
        return;
    FUN_0042b370(DAT_00575200.lines[0], "%s : %d / %d", info.text, DAT_004e5dbc, DAT_004e5db8);

    FUN_004160a0(DAT_00574a18, 0x1ff, &info);
    if (info.text == 0)
        return;
    FUN_0042b370(DAT_00575200.lines[1], "%s : %d / %d", info.text, DAT_004e5dc4, DAT_004e5dc0);

    DAT_00575200.line_count = 2;
    FUN_004165f0(DAT_00573a00, 0, 2, &DAT_00575200, 0, value, 1, 0x5a);

    if (DAT_004dbcf4->extra_text_id != 0) {
        FUN_004160a0(DAT_00574a18, DAT_004dbcf4->extra_text_id, &info);
        if (info.text != 0) {
            strcpy(DAT_00575200.lines[0], info.text);
            DAT_00575200.line_count = 1;
            FUN_004165f0(DAT_00573a00, 0, 1, &DAT_00575200, 0, value, DAT_00573a08, 0x172);
        }
    }
}
