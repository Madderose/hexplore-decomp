#include "hexplore_types.h"

typedef struct Fun00429e90Owner {
    u8 reserved_00[0x10];
    s32 id;
} Fun00429e90Owner;

typedef struct Fun00429e90Entry {
    u32 flags;
    u8 reserved_004[0x04];
    s32 field_08;
    u8 reserved_00c[0x04];
    s32 id;
    u8 reserved_014[0x1a4];
    s32 field_1b8;
    u8 reserved_1bc[0x20];
    Fun00429e90Owner *owner;
    u8 reserved_1e0[0x84];
    u32 state_flags;
    u8 reserved_268[0x168];
} Fun00429e90Entry;

extern u32 DAT_004e5fc4;
extern s32 DAT_004e5fbc;
extern s32 DAT_004e5fc0;
extern s32 DAT_004e60c8;
extern s32 DAT_004e60dc;
extern s32 DAT_004e5f58;
extern Fun00429e90Owner *DAT_004dbcf4;
extern Fun00429e90Entry DAT_0044e400[];

extern s32 FUN_00419900(Fun00429e90Owner *owner, s32 mode, s32 value);
extern s32 FUN_0040a650(s32 first, s32 second);
extern void FUN_004199e0(s32 index, u32 clear_mask, s32 expected_id);
extern s32 FUN_00419990(s32 index, u32 flag_bits, s32 expected_id);
extern s32 FUN_0042a1c0(s32 index, s32 value, s32 mode);
extern void FUN_00429890(s32 id);
extern void FUN_004094f0(Fun00429e90Entry *entry, s32 mode);

// @hexplore 0x00429e90
// src: EXE 0x00429e90
void FUN_00429e90(s32 unused, s32 value)
{
    s32 x = DAT_004e5fbc;
    s32 y = DAT_004e5fc0;
    s32 slot;
    s32 button;
    s32 found;
    Fun00429e90Entry *entry;

    if (DAT_004e5fc4) {
        DAT_004e60c8 = 0;
    }
    found = FUN_00419900(DAT_004dbcf4, 8, value);
    if (found != -1 && (DAT_0044e400[found].flags & 0x10)) {
        DAT_004e5fc4 = 0;
        DAT_004e60dc = -1;
        return;
    }
    slot = -1;
    button = -1;
    if (DAT_004e60dc == -1 && x >= 0xc0 && x < 0x1c0) {
        slot = (x - 0xc0) / 64;
        x -= slot * 64;
        if (x > 0xe8 && y > 0x42) {
            button = slot;
            slot = -1;
        }
    }
    if (button != -1 && (DAT_004e5fc4 & 3)) {
        if ((DAT_0044e400[button].flags & 1)
            && DAT_0044e400[button].owner == DAT_004dbcf4
            && !(DAT_0044e400[button].flags & 0x400)
            && DAT_0044e400[button].id == value) {
            if (DAT_0044e400[button].flags & 0x2000) {
                DAT_0044e400[button].flags &= ~0x2000;
                FUN_0040a650(DAT_004e5f58, 0x1f);
            } else {
                DAT_0044e400[button].flags |= 0x2000;
                FUN_0040a650(DAT_004e5f58, 0x1e);
            }
        }
        DAT_004e5fc4 = 0;
    }
    if (slot == -1 && DAT_004e60dc == -1) {
        DAT_004e5fc4 = 0;
        return;
    }
    if (DAT_004e60dc != -1) {
        slot = DAT_004e60dc;
    }
    entry = &DAT_0044e400[slot];
    if ((entry->flags & 1) && !(entry->flags & 0x10)) {
        if (entry->id != value) {
            DAT_004e5fc4 = 0;
            DAT_004e60dc = -1;
            return;
        }
        if (DAT_004e5fc4 || DAT_004e60dc != -1) {
            if ((DAT_004e5fc4 & 1) || DAT_004e60dc != -1) {
                if (FUN_0042a1c0(slot, value, 0x40000000) == 1) {
                    FUN_0040a650(DAT_004e5f58, 0xc);
                } else {
                    FUN_0040a650(DAT_004e5f58, 0x25);
                }
                if (entry->owner != DAT_004dbcf4) {
                    FUN_00429890(entry->owner->id);
                    FUN_004094f0(entry, 1);
                }
                DAT_004e5fc4 = 0;
            } else if (DAT_004e5fc4 & 2) {
                found = FUN_00419900(DAT_004dbcf4, 8, value);
                if (found != -1 && entry->owner == DAT_004dbcf4 && found != slot
                    && !(entry->flags & 0x10)) {
                    if (entry->flags & 4) {
                        FUN_004199e0(slot, 4, value);
                        DAT_0044e400[slot].field_1b8 = DAT_0044e400[slot].field_08;
                        FUN_0040a650(DAT_004e5f58, 0xe);
                    } else {
                        FUN_00419990(slot, 4, value);
                        DAT_0044e400[slot].field_1b8 = DAT_0044e400[found].field_1b8;
                        FUN_0040a650(DAT_004e5f58, 0xd);
                    }
                } else if (found == slot) {
                    entry->state_flags ^= 1;
                    FUN_0040a650(DAT_004e5f58, 0x12);
                }
                DAT_004e5fc4 = 0;
            }
        }
        DAT_004e60dc = -1;
    } else {
        DAT_004e5fc4 = 0;
        DAT_004e60dc = -1;
    }
}
