#include "hexplore_types.h"

typedef struct Glyph_00416670 {
    u16 unknown_00;
    u16 width;
    u8 unknown_04[8];
} Glyph_00416670;

typedef struct GlyphSet_00416670 {
    u8 unknown_00[0x18];
    s32 glyph_offset;
} GlyphSet_00416670;

typedef struct Font_00416670 {
    u8 unknown_00[0x18];
    GlyphSet_00416670 *set;
    u8 unknown_1c[4];
    s32 line_height;
} Font_00416670;

// @hexplore 0x00416670
// src: EXE 0x00416670
extern "C" void FUN_00416670(const Font_00416670 *font, const char *text, s32 *width, s32 *height)
{
    s32 line_width;

    if (width != 0 && height != 0) {
        line_width = 0;
        *width = 0;
        *height = 0;
        if (font != 0 && text != 0) {
            while (*text != 0) {
                if (*(const u8 *)text > 0x1f) {
                    line_width += ((const Glyph_00416670 *)((const u8 *)font->set
                                   + font->set->glyph_offset))[*(const u8 *)text - 0x20].width;
                } else {
                    switch (*text) {
                    case '\n':
                        if (*width < line_width) {
                            *width = line_width;
                        }
                        line_width = 0;
                        *height += font->line_height;
                        break;
                    }
                }
                text++;
            }
            if (line_width != 0 || *width != 0) {
                *height += font->line_height;
                if (*width < line_width) {
                    *width = line_width;
                }
            }
        }
    }
}
