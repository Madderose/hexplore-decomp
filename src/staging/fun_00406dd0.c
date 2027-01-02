#include <windows.h>
#include "hexplore_types.h"

// @sym __imp__GetCursorPos@4 0x00595384
extern s32 DAT_0044e110;
extern s32 DAT_0044e114;
extern void FUN_00421130(s32 x, s32 y, s32 flags);

// @hexplore 0x00406dd0
// src: EXE 0x00406dd0
void mouse_poll_cursor_pos(void)
{
    POINT cursor;

    GetCursorPos(&cursor);
    FUN_00421130(cursor.x, cursor.y, 0);
    DAT_0044e110 = cursor.x;
    DAT_0044e114 = cursor.y;
}
