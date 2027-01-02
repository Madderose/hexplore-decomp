/* <errno.h> is otherwise unused: its declarations change the MSVC 4.1 symbol-table
   order, which selects the operand order of the abs_y <= abs_x compare. */
#include <errno.h>
#include <stdlib.h>
#include "hexplore_types.h"

typedef struct Fun0040dd10Entry {
    u32 flags;
    u8 reserved_04[0x08];
    s32 field_0c;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1c;
    s32 *field_20;
    s32 *field_24;
    s32 *field_28;
    s32 *field_2c;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3c;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4c;
    s32 field_50;
    u8 reserved_54[0x15];
    u8 field_69;
} Fun0040dd10Entry;

typedef struct Fun0040dd10TypeInfo {
    u32 flags;
    u8 reserved_04[0x04];
    s32 field_08;
    u8 reserved_0c[0x08];
    s32 frames[16];
    s32 field_54;
    s32 field_58;
    u8 reserved_5c[0x04];
} Fun0040dd10TypeInfo;

typedef struct Fun0040dd10Unit {
    u8 reserved_00[0x180];
    s32 times[15];
    s32 field_1bc;
    s32 field_1c0;
    s32 field_1c4;
    u8 reserved_1c8[0x208];
} Fun0040dd10Unit;

extern "C" Fun0040dd10TypeInfo DAT_004401a8[];
extern "C" Fun0040dd10Unit DAT_0044e400[];
extern "C" s32 DAT_00445fe4;
extern "C" u8 DAT_00575a70[];

extern "C" Fun0040dd10Entry *FUN_0040c970(void *owner, s32 type_index, s32 variant);

// @hexplore 0x0040dd10
// src: EXE 0x0040dd10
extern "C" void FUN_0040dd10(void *owner, s32 type_index, s32 variant, u32 spec, s32 from_x, s32 from_y,
                  s32 x, s32 y, s32 mode, s32 *cell_x, s32 *cell_y, s32 *pos_x, s32 *pos_y,
                  s32 notify)
{
    Fun0040dd10TypeInfo *info;
    Fun0040dd10Entry *entry;
    s32 value;
    s32 delta;
    s32 next;
    s32 start;
    Fun0040dd10Unit *unit;
    s32 delta_x;
    s32 delta_y;
    s32 abs_x;
    s32 abs_y;
    s32 length;
    s32 steps;
    s32 limit;

    if (type_index < 0) {
        return;
    }
    info = &DAT_004401a8[type_index];
    entry = FUN_0040c970(owner, type_index, variant);
    if (entry == 0) {
        return;
    }
    entry->field_0c = spec;
    if (spec & 0x80000000) {
        unit = &DAT_0044e400[spec & 0x3ffffff];
        value = info->frames[unit->field_1c0];
        next = info->frames[unit->field_1c0 + 1];
        if (unit->field_1c4 == unit->field_1c0) {
            delta = 0;
        } else {
            start = unit->field_1c0 == 0 ? 0 : unit->times[unit->field_1c0];
            delta = (unit->field_1bc - start) * (next - value) /
                    (unit->times[unit->field_1c0 + 1] - start);
        }
        value += delta;
        if (spec & 0x4000000) {
            value *= 2;
        }
        entry->field_10 = value;
    }
    if (info->flags & 4) {
        entry->field_69 = DAT_00575a70[DAT_00445fe4];
        DAT_00445fe4 += DAT_00575a70[DAT_00445fe4];
        DAT_00445fe4 &= 0xff;
    }
    if ((info->flags & 0x18) && !(info->flags & 2)) {
        if (!cell_x || !cell_y) {
            cell_x = &entry->field_18;
            *cell_x = x >> 4;
            cell_y = &entry->field_1c;
            *cell_y = y >> 4;
        }
        if (!pos_x || !pos_y) {
            entry->field_44 = x;
            pos_x = &entry->field_44;
            entry->field_48 = y;
            pos_y = &entry->field_48;
        }
        entry->field_28 = cell_x;
        entry->field_2c = cell_y;
        entry->field_20 = pos_x;
        entry->field_24 = pos_y;
        entry->field_18 = *entry->field_28;
        entry->field_1c = *entry->field_2c;
        entry->field_44 = *entry->field_20;
        entry->field_48 = *entry->field_24;
        entry->field_38 = entry->field_18;
        entry->field_3c = entry->field_18;
        entry->field_50 = 0;
    }
    if (!(info->flags & 2) && !(spec & 0x8000000)) {
        entry->field_30 = x;
        entry->field_34 = y;
        entry->field_38 = x;
        entry->field_3c = y;
        entry->field_18 = x >> 4;
        entry->field_1c = y >> 4;
        entry->field_44 = x;
        entry->field_48 = y;
        entry->field_50 = mode;
    } else {
        entry->field_50 = mode;
        delta_x = x - from_x;
        delta_y = y - from_y;
        if (delta_x == 0 && delta_y == 0) {
            entry->field_40 = 0;
        } else {
            abs_y = abs(delta_y);
            abs_x = abs(delta_x);
            if (abs_y <= abs_x) {
                delta_y <<= 4;
                from_y += delta_y / abs_x;
                if (delta_x >= 0) {
                    from_x += 0x10;
                } else {
                    from_x -= 0x10;
                }
            } else {
                from_x += (delta_x << 4) / abs_y;
                if (delta_y >= 0) {
                    from_y += 0x10;
                } else {
                    from_y -= 0x10;
                }
            }
            delta_x = x - from_x;
            delta_y = y - from_y;
            entry->field_30 = from_x;
            entry->field_34 = from_y;
            if (delta_x < 0) {
                delta_x = -delta_x;
            }
            if (delta_y < 0) {
                delta_y = -delta_y;
            }
            length = delta_x;
            if (delta_y >= delta_x) {
                length = delta_y;
            }
            if (length == 0) {
                length = 1;
            }
            if (length > 0x1e0) {
                length = 0x1e0;
            }
            if (info->flags & 0x40) {
                limit = (info->field_08 - 1) << 4;
                if (limit < length) {
                    entry->field_40 = limit;
                } else {
                    entry->field_40 = length;
                }
            } else {
                entry->field_40 = 0x1e0;
            }
            steps = 0x1e0 / length;
            if (steps & 1) {
                steps++;
            }
            delta_x = (x - entry->field_30) * steps;
            delta_y = (y - entry->field_34) * steps;
        }
        entry->field_38 = entry->field_30 + delta_x;
        entry->field_3c = entry->field_34 + delta_y;
        entry->field_18 = entry->field_30 >> 4;
        entry->field_1c = entry->field_34 >> 4;
        entry->field_44 = entry->field_30;
        entry->field_48 = entry->field_34;
    }
    if (notify == 1) {
        if (!(entry->flags & 5)) {
            if (info->field_58 != -1) {
                entry->field_14 = info->field_58;
            }
        } else {
            if (info->field_54 != -1) {
                entry->field_14 = info->field_54;
            }
        }
    }
}
