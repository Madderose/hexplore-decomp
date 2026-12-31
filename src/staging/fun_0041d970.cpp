#include "hexplore_types.h"

extern "C" {

extern s32 FUN_00415d00(s32 limit);

typedef struct Fun0041d970History {
    s32 last_index;
} Fun0041d970History;

extern Fun0041d970History DAT_00453bb8;

// @hexplore 0x0041d970
// src: EXE 0x0041d970
s32 FUN_0041d970(s32 group)
{
    s32 first;
    s32 count;

    switch (group) {
    case 0:
        first = 5;
        count = 6;
        break;
    case 1:
        first = 11;
        count = 2;
        break;
    case 2:
        first = 2;
        count = 2;
        break;
    case 3:
        first = 21;
        count = 3;
        break;
    default:
        return -1;
    }
    {
        s32 value = FUN_00415d00(count - 1);

        if (value == DAT_00453bb8.last_index) {
            value++;
        }
        DAT_00453bb8.last_index = value;
        return first + value % count;
    }
}

}
