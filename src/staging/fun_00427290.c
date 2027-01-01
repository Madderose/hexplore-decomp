#include <math.h>
#include <string.h>
#include "hexplore_types.h"


typedef struct Fun00427290Player {
    u8 unknown_000[0xb0];
    double x;
    double y;
    s32 angle;
    u8 unknown_0c4[0x30];
    s32 field_f4;
} Fun00427290Player;

typedef struct Fun00427290Unit {
    u8 unknown_000[0x1f4];
    s32 value_x;
    s32 value_y;
    u8 unknown_1fc[0x68];
    u32 flags;
    u8 unknown_268[0x168];
} Fun00427290Unit;

extern const double DAT_0043e128;
extern const double DAT_0043e120;
extern u32 DAT_004e6098;
extern s32 DAT_0044e11c;
extern u32 DAT_0044e120;
extern u32 DAT_0044e124;
extern s32 DAT_004e5fb8;
extern s32 DAT_004e5fe4;
extern Fun00427290Player *DAT_004dbcf4;
extern s32 DAT_004e6100;
extern s32 DAT_004e60fc;
extern s32 DAT_004e5f68;
extern Fun00427290Unit DAT_0044e400[]; // @sym _DAT_0044e400 0x0044e400
extern s32 DAT_004e60c8;
extern s32 DAT_004e5fc4;
extern s32 DAT_004e5f70;
extern s32 DAT_004e5f74;
extern s32 DAT_004e5f58;
extern char DAT_004e5ff8[];
extern s32 DAT_004e607c;
extern s32 DAT_004e60dc;
extern s32 DAT_004e609c;

extern s32 FUN_00415b40(void);
extern u32 FUN_00415bd0(void);
extern s32 FUN_00419900(Fun00427290Player *player, u32 flag_mask, s32 expected_key);
extern s32 FUN_00416b10(void);
extern void FUN_004149e0(void);
extern void FUN_0040a650(s32 first, s32 second);
extern void FUN_00414a70(s32 index, s32 cell_x, s32 cell_y);
extern void FUN_00415fa0(char *text, s32 limit, s32 length, s32 cursor);
extern s32 FUN_00416d40(void);
extern void FUN_00414bc0(void);
extern void FUN_00414b90(void);
extern void FUN_00413a80(s32 mode);
extern void FUN_00415670(void);

// @hexplore 0x00427290
// src: EXE 0x00427290
void FUN_00427290(void)
{
    s32 index;
    s32 side;
    s32 now;
    s32 step;
    s32 moved;

    if (DAT_004e6098 & 6) {
        return;
    }
    DAT_0044e11c = FUN_00415b40();
    DAT_0044e124 = FUN_00415bd0();
    if (DAT_004e5fb8) {
        DAT_0044e124 = 0;
        if (DAT_0044e11c != 0x1b && DAT_0044e11c != 0x72) {
            DAT_0044e11c = 0;
        }
    }
    index = FUN_00419900(DAT_004dbcf4, 8, DAT_004e5fe4);
    side = (DAT_004dbcf4->angle - 0x200) & 0x7ff;
    now = FUN_00416b10();
    if (!DAT_004e6100) {
        DAT_004e60fc = now - 100;
    }
    step = (now - DAT_004e60fc) * DAT_004e5f68 / 1000;
    moved = 0;
    if (DAT_0044e124 & 0x10) {
        DAT_004dbcf4->angle += step;
        moved = 1;
    }
    if (DAT_0044e124 & 0x40) {
        DAT_004dbcf4->angle -= step;
        moved = 1;
    }
    if (DAT_0044e124 & 0x81) {
        DAT_004dbcf4->x -= cos(DAT_004dbcf4->angle * DAT_0043e120 * DAT_0043e128) * step;
        DAT_004dbcf4->y -= sin(DAT_004dbcf4->angle * DAT_0043e120 * DAT_0043e128) * step;
        moved = 1;
    }
    if (DAT_0044e124 & 0x22) {
        DAT_004dbcf4->x -= cos(side * DAT_0043e120 * DAT_0043e128) * (step * 2);
        DAT_004dbcf4->y -= sin(side * DAT_0043e120 * DAT_0043e128) * (step * 2);
        moved = 1;
    }
    if (DAT_0044e124 & 0x204) {
        DAT_004dbcf4->x += cos(DAT_004dbcf4->angle * DAT_0043e120 * DAT_0043e128) * step;
        DAT_004dbcf4->y += sin(DAT_004dbcf4->angle * DAT_0043e120 * DAT_0043e128) * step;
        moved = 1;
    }
    if (DAT_0044e124 & 0x108) {
        DAT_004dbcf4->x += cos(side * DAT_0043e120 * DAT_0043e128) * (step * 2);
        DAT_004dbcf4->y += sin(side * DAT_0043e120 * DAT_0043e128) * (step * 2);
        moved = 1;
    }
    if (moved) {
        DAT_004e60fc = now;
        DAT_004e6100 = 1;
        if (index != -1) {
            DAT_0044e400[index].flags &= ~1;
        }
    } else {
        DAT_004e6100 = 0;
    }
    if (DAT_0044e120 & 2) {
        DAT_004e60c8 = 1;
        DAT_004e5fc4 = 0;
        DAT_0044e120 &= ~2;
    }

    switch (DAT_0044e11c) {
    case 0:
        break;
    case 9:
        if (!DAT_004e5f70) {
            if (!DAT_004e5f74) {
                if (DAT_004dbcf4->field_f4) {
                    FUN_004149e0();
                } else {
                    FUN_0040a650(DAT_004e5f58, 0xf);
                }
            } else if (index != -1) {
                FUN_00414a70(index, DAT_0044e400[index].value_x >> 3,
                             DAT_0044e400[index].value_y >> 3);
            }
        }
        DAT_0044e11c = 0;
        break;
    case 0xd:
        strcpy(DAT_004e5ff8, ">>> : ");
        DAT_004e607c = 1;
        FUN_00415fa0(DAT_004e5ff8, 0x80, strlen(DAT_004e5ff8), strlen(DAT_004e5ff8));
        DAT_0044e11c = 0;
        break;
    case 0x13:
    case 'P':
        if (!DAT_004e6098) {
            if (FUN_00416d40()) {
                FUN_00414bc0();
            } else {
                FUN_00414b90();
            }
        }
        DAT_0044e11c = 0;
        break;
    case 0x1b:
        FUN_00413a80(1);
        DAT_0044e11c = 0;
        break;
    case 0x20:
        DAT_004e60c8 = 0;
        DAT_004e5fc4 = 0;
        FUN_00415670();
        DAT_0044e11c = 0;
        break;
    case '1':
        if (!DAT_004e5f70) {
            DAT_004e60dc = 0;
            DAT_004e5fc4 = 0;
            DAT_004e60c8 = 0;
        }
        DAT_0044e11c = 0;
        break;
    case '2':
        if (!DAT_004e5f70) {
            DAT_004e5fc4 = 0;
            DAT_004e60c8 = 0;
            DAT_004e60dc = 1;
        }
        DAT_0044e11c = 0;
        break;
    case '3':
        if (!DAT_004e5f70) {
            DAT_004e5fc4 = 0;
            DAT_004e60c8 = 0;
            DAT_004e60dc = 2;
        }
        DAT_0044e11c = 0;
        break;
    case '4':
        if (!DAT_004e5f70) {
            DAT_004e5fc4 = 0;
            DAT_004e60c8 = 0;
            DAT_004e60dc = 3;
        }
        DAT_0044e11c = 0;
        break;
    case 'D':
        DAT_0044e11c = 0;
        break;
    case 'R':
        DAT_0044e11c = 0;
        break;
    case 'S':
        DAT_0044e11c = 0;
        break;
    case 0x71:
        FUN_00413a80(2);
        DAT_0044e11c = 0;
        break;
    case 0x72:
        FUN_00413a80(3);
        DAT_0044e11c = 0;
        break;
    case 0x7a:
        DAT_004e609c++;
        if (DAT_004e609c > 1) {
            DAT_004e609c = 0;
        }
        DAT_0044e11c = 0;
        break;
    case 0x7b:
        DAT_0044e11c = 0;
        break;
    case 0xde:
        DAT_004e60c8 = 1;
        DAT_004e60dc = -1;
        DAT_004e5fc4 = 0;
        DAT_0044e11c = 0;
        break;
    default:
        DAT_0044e11c = 0;
        break;
    }
}
