#include "hexplore_types.h"

typedef struct Glyph_004164c0 {
    u16 unknown_00;
    u16 width;
    u8 unknown_04[8];
} Glyph_004164c0;

typedef struct GlyphSet_004164c0 {
    u8 unknown_00[0x18];
    s32 glyph_offset;
} GlyphSet_004164c0;

typedef struct Font_004164c0 {
    u8 unknown_00[8];
    s32 left;
    s32 right;
    u8 unknown_10[8];
    GlyphSet_004164c0 *set;
    u8 unknown_1c[4];
    s32 line_height;
} Font_004164c0;

extern "C" void FUN_00416670(const Font_004164c0 *font, const char *text, s32 *width, s32 *height);
extern "C" void FUN_0041e4d0(const Font_004164c0 *font, s32 glyph_offset, void *target, s32 x, s32 y);

// @hexplore 0x004164c0
// src: EXE 0x004164c0
extern "C" void FUN_004164c0(const Font_004164c0 *font, const char *text, s32 align,
                             void *target, s32 x, s32 y)
{
    s32 offset_x;
    s32 width;
    s32 height;
    s32 start_x;
    const Glyph_004164c0 *glyph;

    if (font != 0 && text != 0 && target != 0) {
        switch (align) {
        case 0:
            offset_x = 0;
            break;
        case 1:
            FUN_00416670(font, text, &width, &height);
            offset_x = (font->right - font->left - width) / 2;
            break;
        case 2:
            FUN_00416670(font, text, &width, &height);
            offset_x = font->right - font->left - width;
            break;
        default:
            offset_x = 0;
            break;
        }

        start_x = x;
        while (*text != 0) {
            if (*(const u8 *)text > 0x1f) {
                glyph = (const Glyph_004164c0 *)((const u8 *)font->set + font->set->glyph_offset)
                        + (*(const u8 *)text - 0x20);
                FUN_0041e4d0(font, (const u8 *)glyph - (const u8 *)font->set, target,
                             x + offset_x, y);
                x += glyph->width;
            } else {
                switch (*text) {
                case '\n':
                    x = start_x;
                    y += font->line_height;
                    break;
                }
            }
            text++;
        }
    }
}
