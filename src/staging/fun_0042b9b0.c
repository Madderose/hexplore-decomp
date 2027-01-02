#include "hexplore_types.h"

/* C runtime locale state: multibyte maximum and character class table. */
extern s32 DAT_004e6574;
extern u16* DAT_004e6368;
extern s32 FUN_0042ea40(s32 ch, s32 mask);

#define FUN_0042B9B0_CTYPE(ch, mask) \
    (DAT_004e6574 > 1 ? FUN_0042ea40((ch), (mask)) : DAT_004e6368[(ch)] & (mask))
#define FUN_0042B9B0_DIGIT 0x04
#define FUN_0042B9B0_SPACE 0x08

// @hexplore 0x0042b9b0
// src: CRT_LIB atox.obj::_atol
// Behaves as the C runtime atol.
s32 crt_atol(const u8* text)
{
    s32 ch;
    s32 total;
    s32 sign;

    while (FUN_0042B9B0_CTYPE(*text, FUN_0042B9B0_SPACE)) {
        ++text;
    }
    ch = *text++;
    sign = ch;
    if (ch == '-' || ch == '+') {
        ch = *text++;
    }
    total = 0;
    while (FUN_0042B9B0_CTYPE(ch, FUN_0042B9B0_DIGIT)) {
        total = 10 * total + (ch - '0');
        ch = *text++;
    }
    if (sign == '-') {
        return -total;
    }
    return total;
}
