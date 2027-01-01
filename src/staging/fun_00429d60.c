#include "hexplore_types.h"

struct Fun00429d60Entry {
    u32 flags;
    u8 reserved_004[0x1b8];
    s32 value_b;
    u8 reserved_1c0[0x08];
    s32 value_a;
    u8 reserved_1cc[0x204];
};

struct Fun00429d60Surface {
    u8 reserved_00[0x08];
    s32 height;
};

struct Fun00429d60Scratch {
    s32 first;
    u8 rest[0x7d4];
};

extern s32 DAT_004e607c;
extern u8 DAT_004e5ff8[];
extern struct Fun00429d60Surface DAT_00573a00;
extern struct Fun00429d60Entry DAT_0044e400[];
extern char DAT_00453bf4[];
extern u8 DAT_00575a10[];
extern u8 DAT_00575a40[];

extern void FUN_00416160(void* surface, void* src, void* scratch);
extern void FUN_004165f0(void* surface, s32 arg1, s32 first, void* scratch,
                         s32 arg4, void* target, s32 height, s32 arg7);
extern void FUN_00412e00(void* target, s32 x, s32 y);
extern s32 FUN_0042b370(char* out, const char* fmt, ...);
extern void FUN_004164c0(void* font, char* text, s32 arg2, void* target, s32 x, s32 y);

// @hexplore 0x00429d60
// src: EXE 0x00429d60
void FUN_00429d60(s32 unused, void* target)
{
    char text[32];
    struct Fun00429d60Scratch scratch;
    s32 i;
    s32 x;
    struct Fun00429d60Entry* entry;

    (void)unused;
    if (DAT_004e607c == 1) {
        FUN_00416160(&DAT_00573a00, DAT_004e5ff8, &scratch);
        FUN_004165f0(&DAT_00573a00, 0, scratch.first, &scratch, 0,
                     target, DAT_00573a00.height, 350);
    }
    FUN_00412e00(target, 350, 150);
    entry = DAT_0044e400;
    x = 200;
    for (i = 0; i < 4; i++) {
        if (entry->flags & 1) {
            FUN_0042b370(text, DAT_00453bf4, entry->value_a);
            FUN_004164c0(DAT_00575a10, text, 0, target, x, 5);
        }
        x += 64;
        entry++;
    }
    entry = DAT_0044e400;
    x = 229;
    for (i = 0; i < 4; i++) {
        if (entry->flags & 1) {
            FUN_0042b370(text, DAT_00453bf4, entry->value_b);
            FUN_004164c0(DAT_00575a40, text, 0, target, x, 5);
        }
        x += 64;
        entry++;
    }
}
