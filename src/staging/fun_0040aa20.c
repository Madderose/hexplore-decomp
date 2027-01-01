/* <stdlib.h> affects MSVC 4.1 register allocation here; it is required to match. */
#include <stdlib.h>

#include "hexplore_types.h"

struct Fun0040aa20Item {
    u32 flags;
    u8 reserved_04[0x10];
};

struct Fun0040aa20Menu {
    s32 field_00;
    void (*callback)(u32 event, s32 value);
    u8 reserved_08[0x04];
    s32 item_count;
    s32 selected;
    u8 reserved_14[0x04];
    struct Fun0040aa20Item items[1];
};

struct Fun0040aa20Glyph {
    u8 reserved_00[0x04];
    s32 data_offset;
    s16 field_08;
};

struct Fun0040aa20Blob {
    u8 reserved_00[0x1c];
    s32 table_offset;
};

struct Fun0040aa20Font {
    u8 reserved_00[0x18];
    u8 *data;
};

extern struct Fun0040aa20Menu *DAT_0044013c;
extern s32 DAT_00440148;
extern struct Fun0040aa20Font *DAT_0044ba88;
extern s32 DAT_004e5f58;
extern s32 DAT_004e7490;
extern s32 FUN_004227b0(s32 first, s32 second);

// @hexplore 0x0040aa20
// src: EXE 0x0040aa20
struct Fun0040aa20Menu *FUN_0040aa20(struct Fun0040aa20Menu *menu)
{
    struct Fun0040aa20Menu *previous = DAT_0044013c;
    s32 i;

    if (!menu && previous) {
        previous->callback(0x80000000, 0);
    }
    if (menu && (menu->items[menu->selected].flags & 0x80000000)) {
        for (i = 0; i < menu->item_count; i++) {
            if (!(menu->items[i].flags & 0x80000000)) {
                menu->selected = i;
                break;
            }
        }
        if (i == menu->item_count) {
            if (!DAT_0044013c) {
                menu->callback(0x80000000, 0);
            }
            return previous;
        }
    }
    DAT_0044013c = menu;
    if (!DAT_00440148) {
        u8 *data = DAT_0044ba88->data;
        struct Fun0040aa20Glyph *glyph = (struct Fun0040aa20Glyph *)
            (data + ((struct Fun0040aa20Blob *)data)->table_offset + 0x30c);

        DAT_00440148 = *(u16 *)(data + glyph->data_offset + 2);
        DAT_004e7490 = -glyph->field_08;
    }
    if (menu) {
        FUN_004227b0(DAT_004e5f58, 0x1c);
        if (!previous) {
            DAT_0044013c->field_00 = (s32)previous;
        }
    }
    return previous;
}
