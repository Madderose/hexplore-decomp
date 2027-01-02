/* <io.h> is otherwise unused: together with declaring DAT_004ea128 last, it gives
   the MSVC 4.1 symbol-table order that matches the row-pointer additions and the
   text line loop compare. */
#include <io.h>
#include <math.h>
#include <string.h>
#include "hexplore_types.h"

struct Fun00414e40Font {
    s32 top;
    s32 bottom;
    u8 reserved_08[0x18];
    s32 line_height;
};

struct Fun00414e40Text {
    char *data;
    s32 field_04;
    s32 field_08;
};

extern s32 DAT_0044cd14;
extern u8 DAT_004eb750[];
extern s32 DAT_004dbcf8;
extern s32 DAT_004e9720;
extern s32 DAT_0044cd18;
extern s32 DAT_004ea138;
extern s32 DAT_004ea134;
extern s32 DAT_004ea140[100];
extern s32 DAT_0044e114;
extern s32 DAT_004ea130;
extern struct Fun00414e40Font DAT_00574210;
extern s32 DAT_004ea2d0;
extern u8 DAT_004c5d70[];
extern void *DAT_00574a18;
extern u8 DAT_00485a70[];
extern u8 DAT_00485970[];
extern s32 DAT_0044e118;
extern s32 DAT_004e5fac;
extern s32 DAT_004ea128;

extern void FUN_00414b90(void);
extern void FUN_00406c70(void *arg0);
extern void FUN_0042ad00(void);
extern void FUN_00422b50(void);
extern void FUN_004235e0(void);
extern s32 FUN_00416b10(void);
extern void FUN_00420380(s32 arg0);
extern u8 *FUN_00416850(void);
extern void FUN_004168b0(void);
extern void FUN_004160a0(void *arg0, s32 line_id, struct Fun00414e40Text *out_text);
extern void FUN_0041f980(void *arg0);
extern void FUN_004164c0(struct Fun00414e40Font *font, char *text, s32 arg2, u8 *surface, s32 x, s32 y);
extern void FUN_0042b860(void *dst, const void *src, s32 size);
extern void FUN_00416710(s32 arg0);
extern s32 FUN_00415b40(void);
extern void FUN_00413fd0(void);

// @sym __ftol 0x0042af6c
// @hexplore 0x00414e40
// src: EXE 0x00414e40
void FUN_00414e40(void)
{
    u8 *surface;
    s32 i;
    s32 y;
    s32 base_line;
    struct Fun00414e40Text text;
    char *draw_text;
    s32 shift;
    s32 first;
    s32 prev_y;
    s32 saved_top;
    s32 saved_bottom;
    s32 row;

    if (DAT_0044cd14 == 0) {
        prev_y = 0;
        FUN_00414b90();
        FUN_00406c70(DAT_004eb750);
        FUN_0042ad00();
        DAT_004dbcf8 = -1;
        FUN_00422b50();
        FUN_004235e0();
        DAT_0044cd14 = 1;
        DAT_004e9720 = FUN_00416b10();
        DAT_0044cd18 = 0;
        DAT_004ea138 = 0xf230;
        DAT_004ea134 = DAT_004e9720 + 1000;
        for (i = 0; i < 100; i++) {
            DAT_004ea140[i] = (s32)(sin(((f64)i * 6.283184) * 0.01) * 8.0);
        }
        FUN_00420380(20000);
        DAT_004ea130 = DAT_0044e114;
        surface = FUN_00416850();
        memset(surface, 0, 0x4b000);
        FUN_004168b0();
    }

    saved_top = DAT_00574210.top;
    saved_bottom = DAT_00574210.bottom;
    DAT_00574210.bottom = 479;
    DAT_00574210.top = 0;
    DAT_004ea2d0 = FUN_00416b10();
    y = 480 - ((u32)(DAT_004ea2d0 - DAT_004e9720) >> 4);
    if (prev_y != y) {
        surface = FUN_00416850();
        for (i = 0; i < 0x4b000; i++) {
            surface[i] = DAT_004c5d70[surface[i]];
        }
        base_line = 0xf230;
        if (y < 0) {
            base_line = 0xf230 - y / DAT_00574210.line_height;
            y %= DAT_00574210.line_height;
            DAT_004ea128 = 480 / DAT_00574210.line_height + 2;
        } else {
            DAT_004ea128 = (480 - y) / DAT_00574210.line_height + 1;
        }
        for (i = 0; i < DAT_004ea128; ++i) {
            FUN_004160a0(DAT_00574a18, base_line + i, &text);
            if (text.data != 0) {
                if (text.data[0] == '{') {
                    switch (text.data[1]) {
                    case 'B':
                    case 'b':
                        FUN_0041f980(DAT_00485a70);
                        break;
                    case 'E':
                    case 'e':
                        DAT_004e9720 = DAT_004ea2d0;
                        break;
                    case 'T':
                    case 't':
                        FUN_0041f980(0);
                        break;
                    }
                    draw_text = text.data + 3;
                } else {
                    FUN_0041f980(DAT_00485970);
                    draw_text = text.data;
                }
                FUN_004164c0(&DAT_00574210, draw_text, 1, surface, 0, i * DAT_00574210.line_height + y);
            }
        }
        for (row = 0; row < 480; row++) {
            shift = DAT_004ea140[row % 100];
            if (shift > 0) {
                FUN_0042b860(surface + shift + row * 640, surface + row * 640, 640 - shift);
            } else if (shift != 0) {
                FUN_0042b860(surface + row * 640, surface - shift + row * 640, 640 + shift);
            }
        }
        first = DAT_004ea140[0];
        FUN_0042b860(DAT_004ea140, &DAT_004ea140[1], 99 * sizeof(s32));
        DAT_004ea140[99] = first;
        FUN_004168b0();
        FUN_00416710(0);
    }

    DAT_00574210.top = saved_top;
    DAT_00574210.bottom = saved_bottom;
    DAT_0044e118 = 0;
    if (FUN_00415b40()) {
        FUN_0041f980(0);
        DAT_0044cd14 = 0;
        FUN_00413fd0();
        DAT_004e5fac = 1;
    }
}
