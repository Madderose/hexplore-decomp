#include "hexplore_types.h"

typedef struct {
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    s32 type;
    s32 value;
} Zone_00421640;

typedef struct {
    Zone_00421640 *zones;
    s32 count;
    s32 unk8;
} ZoneList_00421640;

// @sym _DAT_004d5de0 0x004d5de0
extern "C" ZoneList_00421640 DAT_004d5de0[];

// @hexplore 0x00421640
// src: EXE 0x00421640
extern "C" s32 FUN_00421640(s32 list, s32 x, s32 y, Zone_00421640 **out)
{
    s32 i;

    *out = 0;
    if (list >= 4) {
        return 0;
    }
    for (i = 0; i < DAT_004d5de0[list].count; i++) {
        if (DAT_004d5de0[list].zones[i].type == 1 &&
            x >= DAT_004d5de0[list].zones[i].x &&
            DAT_004d5de0[list].zones[i].x + DAT_004d5de0[list].zones[i].w >= x &&
            y >= DAT_004d5de0[list].zones[i].y &&
            DAT_004d5de0[list].zones[i].y + DAT_004d5de0[list].zones[i].h >= y) {
            *out = &DAT_004d5de0[list].zones[i];
            return DAT_004d5de0[list].zones[i].value;
        }
    }
    return 0;
}
