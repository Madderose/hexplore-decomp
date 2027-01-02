/* Built as C++ with <time.h>; MSVC 4.1 only matches the register order this way. */
#include <time.h>
#include "hexplore_types.h"

struct Fun00403ce0Map;

typedef struct Fun00403ce0Unit {
    u32 flags;
    u32 state;
    u8 unknown_008[4];
    u32 block_mask;
    u8 unknown_010[0x1c];
    u32 hidden;
    u8 unknown_030[0x24];
    s32 alerted;
    u32 alert_time;
    u8 unknown_05c[4];
    s32 target;
    s32 sound;
    u8 unknown_068[8];
    s32 voice;
    struct Fun00403ce0Map* map;
    s32 team;
    u8 unknown_07c[0xc0];
    s32 x;
    s32 y;
    u8 unknown_144[0x20];
} Fun00403ce0Unit;

typedef struct Fun00403ce0Range {
    s32 min_x;
    s32 max_x;
    s32 min_y;
    s32 max_y;
} Fun00403ce0Range;

typedef struct Fun00403ce0Map {
    u8 unknown_00[0x6c];
    Fun00403ce0Unit* units;
    s32 unit_count;
} Fun00403ce0Map;

extern "C" void* DAT_004e5db4;

extern "C" u32 FUN_00416d70(void);
extern "C" s32 FUN_00405060(Fun00403ce0Map* map, s32 x0, s32 y0, s32 x1, s32 y1, s32 mask);
extern "C" void FUN_0040a680(Fun00403ce0Map* map, void* bank, s32 sound, s32* voice, s32 x, s32 y,
                         s32 flags);

static __inline s32 in_range(const Fun00403ce0Range* range, const Fun00403ce0Unit* unit)
{
    return range->min_x <= unit->x && range->max_x >= unit->x &&
           range->min_y <= unit->y && range->max_y >= unit->y;
}

/* Alerts idle units that can see the given unit within seven cells. */
// @hexplore 0x00403ce0
// src: EXE 0x00403ce0
extern "C" void FUN_00403ce0(Fun00403ce0Unit* self)
{
    Fun00403ce0Range range;
    u32 now;
    s32 i;
    Fun00403ce0Unit* unit;

    range.min_x = self->x - 7;
    range.max_x = self->x + 7;
    range.min_y = self->y - 7;
    range.max_y = self->y + 7;
    now = FUN_00416d70();
    unit = self->map->units;

    for (i = 0; i < self->map->unit_count; unit++, i++) {
        if ((unit->flags & 1) && !(unit->hidden & 1) && !(unit->state & 0x312) &&
            unit->alerted != 1 && in_range(&range, unit)) {
            if (FUN_00405060(self->map, self->x, self->y, unit->x, unit->y,
                             self->block_mask & 0xffffff6f) == 1) {
                unit->target = self->target;
                unit->alerted = 1;
                unit->alert_time = now;
                if (unit->team != self->team && unit->sound != -1) {
                    FUN_0040a680(unit->map, DAT_004e5db4, unit->sound, &unit->voice, unit->x,
                                 unit->y, 0);
                }
            }
        }
    }
}
