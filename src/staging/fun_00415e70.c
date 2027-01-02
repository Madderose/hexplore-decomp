/* <errno.h> is not used by name; MSVC 4.1 only matches the register order with it. */
#include <errno.h>
#include "hexplore_types.h"

#define KEY_BACKSPACE 8
#define KEY_ENTER 13
#define KEY_ESCAPE 27
#define CURSOR_GLYPH '_'

extern s32 DAT_0044e0f0;
extern u8 DAT_0044dff0[];
extern char *DAT_004ea3b0;
extern s32 DAT_004ea3b4;
extern s32 DAT_004ea3b8;
extern s32 DAT_004ea3bc;

extern s32 FUN_00415b40(void);
extern s32 FUN_00415b70(void);
extern void FUN_00415ba0(void);
extern s32 FUN_00415c00(void);

// @hexplore 0x00415e70
// src: EXE 0x00415e70
s32 FUN_00415e70(void)
{
    s32 key;
    u32 ch;

    if (DAT_0044e0f0 == 0) {
        return 0;
    }
    while ((key = FUN_00415b40()) != 0) {
        switch (key) {
        case KEY_BACKSPACE:
            if (DAT_004ea3b8 < DAT_004ea3bc) {
                DAT_004ea3bc--;
                DAT_004ea3b0[DAT_004ea3bc] = CURSOR_GLYPH;
                DAT_004ea3b0[DAT_004ea3bc + 1] = 0;
            }
            break;
        case KEY_ENTER:
            FUN_00415c00();
            FUN_00415ba0();
            DAT_004ea3b0[DAT_004ea3bc] = 0;
            DAT_0044e0f0 = 0;
            return DAT_004ea3b0[0] != 0 ? 1 : 2;
        case KEY_ESCAPE:
            FUN_00415c00();
            FUN_00415ba0();
            DAT_004ea3b0[DAT_004ea3bc] = 0;
            DAT_0044e0f0 = 0;
            return 2;
        }
    }
    while ((ch = FUN_00415b70()) != 0) {
        if (DAT_004ea3bc < DAT_004ea3b4 - 2 && ch >= 0x20) {
            u32 mapped = DAT_0044dff0[ch];
            if (mapped != 0) {
                DAT_004ea3b0[DAT_004ea3bc] = (char)mapped;
                DAT_004ea3bc++;
                DAT_004ea3b0[DAT_004ea3bc] = CURSOR_GLYPH;
                DAT_004ea3b0[DAT_004ea3bc + 1] = 0;
            }
        }
    }
    return 3;
}
