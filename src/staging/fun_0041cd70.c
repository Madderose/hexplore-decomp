#include "hexplore_types.h"

typedef struct Fun0041cd70Entry {
    u32 flags;
    u8 unknown_004[0x154];
    s32 values[26];
    s32 current;
    u8 unknown_1c4[4];
    s32 threshold;
    u8 unknown_1cc[0x10];
    s32 selected;
    u8 unknown_1e0[0x40];
    void* image;
    u8 unknown_224[0x94];
    s32 state;
    u8 unknown_2bc[0x114];
} Fun0041cd70Entry;

extern Fun0041cd70Entry DAT_0044e400[4];
extern void* DAT_0044ba88;
extern s32 DAT_004e5fe0;
extern u32 FUN_00416e00(void);
extern void FUN_0041f940(void* image, s32 index, s32 x, s32 y, s32 mode);

// @hexplore 0x0041cd70
// src: EXE 0x0041cd70
void FUN_0041cd70(s32 x, s32 selected)
{
    s32 y = 0xc0;
    Fun0041cd70Entry* entry = DAT_0044e400;
    s32 i;
    u32 blink;

    for (i = 0; i < 4; i++) {
        if (entry->flags & 1) {
            FUN_0041f940(entry->image, 0, x, y, 0);
            if (!(entry->flags & 0x1000)) {
                if (entry->values[entry->current] / 4 > entry->threshold) {
                    if (FUN_00416e00() & 2) {
                        FUN_0041f940(DAT_0044ba88, 0xb, x, y, 0);
                    }
                }
            }
            if (entry->flags & 8) {
                FUN_0041f940(DAT_0044ba88, 1, x, y, 0);
            } else if (entry->flags & 4) {
                FUN_0041f940(DAT_0044ba88, 6, x, y, 0);
            }
            if (entry->state != 12 && entry->state != 10 && entry->state != 11) {
                if (entry->flags & 0x400) {
                    FUN_0041f940(DAT_0044ba88, 0xa, x, y, 0);
                } else if (entry->flags & 2) {
                    FUN_0041f940(DAT_0044ba88, 8, x, y, 0);
                } else {
                    FUN_0041f940(DAT_0044ba88, 9, x, y, 0);
                }
            } else {
                FUN_0041f940(DAT_0044ba88, 7, x, y, 0);
            }
            if (entry->flags & 0x2000) {
                FUN_0041f940(DAT_0044ba88, 0x26, x, y, 0);
            }
            if (entry->selected != selected) {
                FUN_0041f940(DAT_0044ba88, 2, x, y, 0);
            }
            if (entry->flags & 0x1000) {
                FUN_0041f940(DAT_0044ba88, 5, x, y, 0);
            }
        } else {
            FUN_0041f940(DAT_0044ba88, 0, x, y, 0);
        }
        y += 0x40;
        entry++;
    }
    blink = FUN_00416e00();
    if (DAT_004e5fe0 == 0 && (blink & 2)) {
        FUN_0041f940(DAT_0044ba88, 0x37, x, 0x266, 1);
    } else {
        FUN_0041f940(DAT_0044ba88, 0x34, x, 0x266, 1);
    }
    if (DAT_004e5fe0 == 1) {
        FUN_0041f940(DAT_0044ba88, 0x38, x, 0x266, 0x1b);
    } else {
        FUN_0041f940(DAT_0044ba88, 0x35, x, 0x266, 0x1b);
    }
    if (DAT_004e5fe0 == 2) {
        FUN_0041f940(DAT_0044ba88, 0x39, x, 0x266, 0x35);
    } else {
        FUN_0041f940(DAT_0044ba88, 0x36, x, 0x266, 0x35);
    }
}
