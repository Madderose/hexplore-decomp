#include <stdlib.h>
#include "hexplore_types.h"

typedef struct Fun0040ca60Anchor {
    u8 unknown_000[0x1dc];
} Fun0040ca60Anchor;

typedef struct Fun0040ca60Owner {
    u32 flags;
    u8 unknown_004[0x1f0];
    Fun0040ca60Anchor anchor;
} Fun0040ca60Owner;

typedef struct Fun0040ca60Slot {
    s32 active;
    u8 unknown_004[0x04];
    s32 type;
    u8 unknown_00c[0x08];
    s32 sound;
    u8 unknown_018[0x08];
    Fun0040ca60Anchor *target;
    u8 unknown_024[0x48];
} Fun0040ca60Slot;

typedef struct Fun0040ca60TypeInfo {
    u32 flags;
    u8 unknown_004[0x5c];
} Fun0040ca60TypeInfo;

extern "C" Fun0040ca60TypeInfo DAT_004401a8[];
extern "C" Fun0040ca60Owner DAT_0044e400[4];
extern "C" Fun0040ca60Slot DAT_004ddf18[300];

extern "C" void FUN_00422970(s32 handle);

// @hexplore 0x0040ca60
// src: EXE 0x0040ca60
extern "C" void FUN_0040ca60(Fun0040ca60Slot *slot)
{
    s32 i;
    s32 j;
    s32 found;
    Fun0040ca60Slot *other;

    if (slot->sound != -1) {
        FUN_00422970(slot->sound);
    }
    if (DAT_004401a8[slot->type].flags & 0x10) {
        for (i = 0; i < 4; i++) {
            if (&DAT_0044e400[i].anchor == slot->target) {
                if (DAT_004401a8[slot->type].flags & 0x20000) {
                    other = DAT_004ddf18;
                    j = 0;
                    found = 0;
                    for (; j < 300; other++, j++) {
                        if (other->active && other != slot &&
                            &DAT_0044e400[i].anchor == other->target &&
                            (DAT_004401a8[other->type].flags & 0x20000)) {
                            found = 1;
                            break;
                        }
                    }
                    if (!found) {
                        DAT_0044e400[i].flags &= 0xffff7fff;
                    }
                }
                if (DAT_004401a8[slot->type].flags & 0x40000) {
                    other = DAT_004ddf18;
                    j = 0;
                    found = 0;
                    for (; j < 300; other++, j++) {
                        if (other->active && other != slot &&
                            &DAT_0044e400[i].anchor == other->target &&
                            (DAT_004401a8[other->type].flags & 0x40000)) {
                            found = 1;
                            break;
                        }
                    }
                    if (!found) {
                        DAT_0044e400[i].flags &= 0xfffeffff;
                    }
                }
                break;
            }
        }
    }
    slot->active = 0;
}
