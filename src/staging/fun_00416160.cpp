#include <string.h>
#include "hexplore_types.h"

#define FUN_00416160_MAX_LINES 25
#define FUN_00416160_LINE_SIZE 80
#define FUN_00416160_FIRST_GLYPH 32
#define FUN_00416160_LAST_CONTROL 31

typedef struct Fun00416160Glyph {
    u16 field_00;
    u16 advance;
    u8 unknown_04[0x8];
} Fun00416160Glyph;

typedef struct Fun00416160FontData {
    u8 unknown_00[0x18];
    u32 glyph_offset;
} Fun00416160FontData;

typedef struct Fun00416160Box {
    u8 unknown_00[0x8];
    s32 left;
    s32 right;
    u8 unknown_10[0x8];
    Fun00416160FontData *font;
} Fun00416160Box;

typedef struct Fun00416160Lines {
    s32 line_count;
    char lines[FUN_00416160_MAX_LINES][FUN_00416160_LINE_SIZE];
    s32 max_right;
} Fun00416160Lines;

// @hexplore 0x00416160
// src: EXE 0x00416160
extern "C" s32 FUN_00416160(Fun00416160Box *box, char *text, Fun00416160Lines *out)
{
    s32 count;
    char *cursor;
    char *line_start;
    char *last_space;
    s32 pen_x;
    s32 space_x;

    if (box == 0 || text == 0 || out == 0) {
        return 0;
    }

    last_space = 0;
    count = 0;
    line_start = text;
    cursor = text;
    pen_x = box->left;
    out->max_right = pen_x;

    while (*cursor != 0) {
        if (count >= FUN_00416160_MAX_LINES) {
            break;
        }

        /* Bytes above the control range are printable and have a glyph. */
        if (*(u8 *)cursor > FUN_00416160_LAST_CONTROL) {
            Fun00416160Glyph *glyph = (Fun00416160Glyph *)((u8 *)box->font + box->font->glyph_offset) +
                                      (*(u8 *)cursor - FUN_00416160_FIRST_GLYPH);
            s32 advance = glyph->advance;

            pen_x += advance;
            if (box->right >= pen_x && cursor - line_start < FUN_00416160_LINE_SIZE - 1) {
                if (*cursor == ' ') {
                    last_space = cursor;
                    space_x = pen_x - advance;
                }
            } else if (last_space != 0) {
                cursor = last_space;
                memcpy(out->lines[count], line_start, last_space - line_start);
                out->lines[count][last_space - line_start] = 0;
                count++;
                line_start = last_space + 1;
                if (out->max_right + 1 < space_x) {
                    out->max_right = space_x - 1;
                }
                pen_x = box->left;
                last_space = 0;
            } else {
                memcpy(out->lines[count], line_start, cursor - line_start);
                out->lines[count][cursor - line_start] = 0;
                count++;
                line_start = cursor;
                if (*cursor != ' ') {
                    cursor--;
                } else {
                    line_start++;
                }
                pen_x -= glyph->advance + 1;
                if (out->max_right < pen_x) {
                    out->max_right = pen_x;
                }
                pen_x = box->left;
            }
        } else {
            switch (*cursor) {
            case '\n':
                memcpy(out->lines[count], line_start, cursor - line_start);
                out->lines[count][cursor - line_start] = 0;
                count++;
                line_start = cursor + 1;
                if (out->max_right + 1 < pen_x) {
                    out->max_right = pen_x - 1;
                }
                pen_x = box->left;
                last_space = 0;
                break;
            }
        }
        cursor++;
    }

    if (count < FUN_00416160_MAX_LINES) {
        if (line_start != cursor) {
            memcpy(out->lines[count], line_start, cursor - line_start);
            out->lines[count][cursor - line_start] = 0;
            count++;
            if (out->max_right + 1 < pen_x) {
                out->max_right = pen_x - 1;
            }
        }
        out->line_count = count;
        return count;
    }

    out->line_count = FUN_00416160_MAX_LINES;
    return -1;
}
