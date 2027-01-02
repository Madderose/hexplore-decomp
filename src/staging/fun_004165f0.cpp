#include "hexplore_types.h"

struct Fun004165f0Font {
    u8 reserved_00[0x1c];
    s32 line_gap;
    s32 line_height;
};

struct Fun004165f0List {
    s32 count;
    char lines[1][0x50];
};

extern "C" void FUN_004164c0(const Fun004165f0Font *font, const char *text, s32 align,
                             void *target, s32 x, s32 y);

// @hexplore 0x004165f0
// src: EXE 0x004165f0
extern "C" void FUN_004165f0(const Fun004165f0Font *font, s32 first, s32 count,
                             const Fun004165f0List *list, s32 align, void *target,
                             s32 x, s32 y)
{
    s32 index;

    if (font != 0 && list != 0 && target != 0) {
        for (index = first; index < first + count; index++) {
            if (index >= list->count) {
                break;
            }
            FUN_004164c0(font, list->lines[index], align, target, x, y);
            y += font->line_gap + font->line_height;
        }
    }
}
