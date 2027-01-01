/* <string.h> affects MSVC 4.1 compare operand order in this unit. */
#include <string.h>
#include "hexplore_types.h"

extern u32 DAT_0044cdcc;
extern u32 DAT_0044cdd0;
extern u32 DAT_0044cdd4;
extern u32 DAT_0044cdd8;
extern s32 DAT_0044cddc;
extern u32 DAT_0044e120;
extern s32 DAT_004e5f58;
extern u32 DAT_004ea2d8;
extern s32 DAT_004ea2e0[10];
extern s32 DAT_004ea308[10];
extern s32 DAT_004ea330[32];

extern s32 FUN_004227b0(s32 first, s32 second);

// @hexplore 0x004159a0
// src: EXE 0x004159a0
s32 FUN_004159a0(u32 message, s32 key, u32 flags)
{
    s32 i;
    u32 next;

    switch (message) {
    case 0x100:
        switch (key) {
        default:
            for (i = 0; i < 32; i++) {
                if (DAT_004ea330[i] == key) {
                    DAT_004ea2d8 |= 1 << i;
                    break;
                }
            }
            next = (DAT_0044cdcc + 1) % 10;
            if (next != DAT_0044cdd0) {
                if (key == 8 || !(flags & 0x40000000)) {
                    DAT_004ea2e0[DAT_0044cdcc] = key;
                    DAT_0044cdcc = next;
                }
            } else if (key != 8) {
                FUN_004227b0(DAT_004e5f58, 0x14);
            }
            break;
        case 0x10:
            DAT_0044e120 |= 1;
            break;
        case 0x11:
            if (!(flags & 0x40000000)) {
                DAT_0044e120 |= 2;
            }
            break;
        }
        return 1;
    case 0x101:
        switch (key) {
        default:
            for (i = 0; i < 32; i++) {
                if (DAT_004ea330[i] == key) {
                    DAT_004ea2d8 &= ~(1 << i);
                    break;
                }
            }
            break;
        case 0x10:
            DAT_0044e120 &= ~1;
            break;
        case 0x11:
            break;
        }
        break;
    case 0x102:
        if (DAT_0044cddc) {
            next = (DAT_0044cdd4 + 1) % 10;
            if (next != DAT_0044cdd8) {
                DAT_004ea308[DAT_0044cdd4] = key;
                DAT_0044cdd4 = next;
            } else {
                FUN_004227b0(DAT_004e5f58, 0x14);
            }
        }
        break;
    default:
        return 0;
    }
}
