#include <math.h>
#include "hexplore_types.h"

typedef struct Fun00426a70Player {
    u8 unknown_000[0xb0];
    double x;
    double y;
    s32 angle;
} Fun00426a70Player;

typedef struct Fun00426a70Unit {
    u8 unknown_000[0x264];
    u32 flags;
    u8 unknown_268[0x168];
} Fun00426a70Unit;

typedef struct Fun00426a70Zone Fun00426a70Zone;

extern const double DAT_0043e128;
extern const double DAT_0043e120;
extern u32 DAT_004e6098;
extern s32 DAT_004e5fe4;
extern s32 DAT_0044e110;
extern s32 DAT_0044e114;
extern u32 DAT_0044e120;
extern s32 DAT_0044e128;
extern s32 DAT_0044e12c;
extern Fun00426a70Player *DAT_004dbcf4;
extern Fun00426a70Unit DAT_0044e400[]; // @sym _DAT_0044e400 0x0044e400
extern s32 DAT_004eb750[];
extern s32 DAT_004e5f58;
extern s32 DAT_004e5f68;
extern s32 DAT_004e5f70;
extern s32 DAT_004e5f74;
extern u32 DAT_004e5fb0;
extern s32 DAT_004e5fb8;
extern u32 DAT_004e5fc4;
extern s32 DAT_004e5fd4;
extern s32 DAT_004e5fd8;
extern s32 DAT_004e60c8;
extern s32 DAT_004e60cc;
extern s32 DAT_004e60d0;
extern s32 DAT_004e60dc;
extern s32 DAT_004e60e4;
extern s32 DAT_004e60e8;
extern s32 DAT_004e60ec;
extern s32 DAT_004e60f0;
extern s32 DAT_004e60f4;
extern s32 DAT_004e60f8;

extern s32 FUN_00421640(s32 list, s32 x, s32 y, Fun00426a70Zone **out);
extern void FUN_00429e90(Fun00426a70Zone *zone, s32 value);
extern void FUN_0042a3e0(Fun00426a70Zone *zone, s32 value);
extern void FUN_00414870(s32 value);
extern s32 FUN_00416b10(void);
extern void FUN_00406e10(s32 *fields, s32 value);
extern void FUN_00406c60(s32 *fields, s32 value);
extern s32 FUN_00419900(Fun00426a70Player *player, u32 flag_mask, s32 expected_key);
extern s32 FUN_00415c20(s32 delta_x, s32 delta_y, s32 scale);
extern void FUN_00414a70(s32 index, s32 cell_x, s32 cell_y);
extern void FUN_0040a650(s32 first, s32 second);
extern void FUN_00414b20(s32 mode);
extern s32 FUN_00414650(Fun00426a70Player *player);
extern void FUN_0040bee0(Fun00426a70Player *player, Fun00426a70Zone *zone, s32 value);

// @hexplore 0x00426a70
// src: EXE 0x00426a70
void FUN_00426a70(void)
{
    Fun00426a70Zone *zone;
    s32 now;
    s32 turned;
    s32 action;
    s32 side;
    s32 index;
    s32 speed;
    s32 heading;
    s32 delta;
    s32 result;

    if (DAT_004e6098 & 6) {
        FUN_00429e90(zone, DAT_004e5fe4);
        FUN_0042a3e0(zone, DAT_004e5fe4);
        FUN_00414870(0);
        return;
    }
    turned = 0;
    action = FUN_00421640(0, DAT_0044e110, DAT_0044e114, &zone);
    if (DAT_004e60ec != -1) {
        action = 1;
    }
    if (DAT_004e60f8 == 1) {
        action = 2;
    }
    side = (DAT_004dbcf4->angle - 0x200) & 0x7ff;
    now = FUN_00416b10();
    FUN_00406e10(DAT_004eb750, 0);
    index = FUN_00419900(DAT_004dbcf4, 8, DAT_004e5fe4);

    if (!DAT_004e5fc4) {
        if (!DAT_004e60f8
            && (!DAT_0044e110 || !DAT_0044e114 || DAT_0044e128 - DAT_0044e110 == 1
                || DAT_0044e12c - DAT_0044e114 == 1)) {
            if (!DAT_004e60e8) {
                DAT_004e60e4 = now;
                DAT_004e60f0 = DAT_0044e110;
                DAT_004e60f4 = DAT_0044e114;
            }
            speed = (now - DAT_004e60e4) * DAT_004e5f68 / 1000;
            if (!DAT_0044e114) {
                DAT_004dbcf4->x -= cos(side * DAT_0043e120 * DAT_0043e128) * (speed * 2);
                DAT_004dbcf4->y -= sin(side * DAT_0043e120 * DAT_0043e128) * (speed * 2);
                DAT_004dbcf4->angle &= 0x7ff;
                FUN_00406e10(DAT_004eb750, 4);
            }
            if (DAT_0044e12c - DAT_0044e114 == 1) {
                DAT_004dbcf4->x += cos(side * DAT_0043e120 * DAT_0043e128) * (speed * 2);
                DAT_004dbcf4->y += sin(side * DAT_0043e120 * DAT_0043e128) * (speed * 2);
                DAT_004dbcf4->angle &= 0x7ff;
                FUN_00406e10(DAT_004eb750, 8);
            }
            if (!DAT_0044e110) {
                DAT_004dbcf4->x -= cos(DAT_004dbcf4->angle * DAT_0043e120 * DAT_0043e128) * speed;
                DAT_004dbcf4->y -= sin(DAT_004dbcf4->angle * DAT_0043e120 * DAT_0043e128) * speed;
                DAT_004dbcf4->angle &= 0x7ff;
                FUN_00406e10(DAT_004eb750, 6);
            }
            if (DAT_0044e128 - DAT_0044e110 == 1) {
                DAT_004dbcf4->x += cos(DAT_004dbcf4->angle * DAT_0043e120 * DAT_0043e128) * speed;
                DAT_004dbcf4->y += sin(DAT_004dbcf4->angle * DAT_0043e120 * DAT_0043e128) * speed;
                DAT_004dbcf4->angle &= 0x7ff;
                FUN_00406e10(DAT_004eb750, 2);
            }
            if (!DAT_0044e110 && !DAT_0044e114) {
                FUN_00406e10(DAT_004eb750, 5);
            } else if (!DAT_0044e110 && DAT_0044e12c - DAT_0044e114 == 1) {
                FUN_00406e10(DAT_004eb750, 7);
            } else if (DAT_0044e128 - DAT_0044e110 == 1 && DAT_0044e12c - DAT_0044e114 == 1) {
                FUN_00406e10(DAT_004eb750, 9);
            } else if (DAT_0044e128 - DAT_0044e110 == 1 && !DAT_0044e114) {
                FUN_00406e10(DAT_004eb750, 3);
            }
            DAT_004e60e8 = 1;
            DAT_004e60e4 = now;
        } else {
            DAT_004e60e8 = 0;
        }
    }

    if (!DAT_004e60f8) {
        if (action == 1 || !DAT_0044e110 || !DAT_0044e114 || DAT_0044e128 - DAT_0044e110 == 1
            || DAT_0044e12c - DAT_0044e114 == 1) {
            if ((DAT_0044e120 & 1) && (DAT_004e5fc4 & 1)) {
                DAT_004e60c8 = 1;
                DAT_004e60ec = -1;
                DAT_0044e120 &= ~2;
                DAT_004e5fc4 = 0;
                turned = 0;
            }
            if (DAT_004e5fc4 & 8) {
                DAT_004e5fc4 &= ~2;
                if (DAT_004e60ec == -1) {
                    DAT_004e60ec = 0x800 - FUN_00415c20(DAT_004e60cc - 0x140, -DAT_004e60d0, 0x800);
                }
                heading = 0x800 - FUN_00415c20(DAT_0044e110 - 0x140, -DAT_0044e114, 0x800);
                delta = heading - DAT_004e60ec;
                if (delta > 0x400) {
                    delta -= 0x800;
                }
                if (delta < -0x400) {
                    delta += 0x800;
                }
                DAT_004dbcf4->angle += delta * 2;
                DAT_004e60ec = heading;
                DAT_004dbcf4->angle &= 0x7ff;
                turned = 1;
                DAT_0044e400[index].flags &= ~1;
                DAT_004e5fc4 &= ~2;
            }
        }
    }

    if (DAT_004e5f74 == 1 && action == 1 && !DAT_004e5f70 && (DAT_004e5fc4 & 1)) {
        if (index != -1) {
            FUN_00414a70(index, DAT_004e5fd4, DAT_004e5fd8);
            DAT_0044e400[index].flags &= ~1;
        }
        DAT_004e5fc4 = 0;
    }
    if (action == 8 && index != -1 && (DAT_004e5fc4 & 3)) {
        DAT_0044e400[index].flags ^= 1;
        FUN_0040a650(DAT_004e5f58, 0x12);
        DAT_004e5fc4 = 0;
    }
    if (DAT_004e5fb0 & 2) {
        if (action == 3 || DAT_004e60dc != -1) {
            FUN_00429e90(zone, DAT_004e5fe4);
            if (action == 3) {
                FUN_00406e10(DAT_004eb750, 0);
            }
        }
        if (action == 4) {
            FUN_0042a3e0(zone, DAT_004e5fe4);
            if (action == 4) {
                FUN_00406e10(DAT_004eb750, 0);
            }
        }
        if (action == 5 || action == 6 || action == 7) {
            FUN_00414b20(action);
            FUN_00406e10(DAT_004eb750, 0);
            DAT_004e5fc4 = 0;
        }
        result = 0;
        if (!DAT_004e5fb8 && (DAT_004e6098 == 1 || !DAT_004e6098)) {
            result = FUN_00414650(DAT_004dbcf4);
        }
        if (result) {
            FUN_00414870(result);
            DAT_004e60c8 = 0;
            DAT_004e60dc = -1;
            DAT_004e5fc4 = 0;
        }
    }
    if (action == 2) {
        FUN_00406e10(DAT_004eb750, 0);
        if (DAT_004e5fc4) {
            FUN_0040bee0(DAT_004dbcf4, zone, DAT_004e5fe4);
            DAT_004e60f8 = 1;
        } else {
            DAT_004e60f8 = 0;
        }
        DAT_004e5fc4 = 0;
    }
    if (turned == 1) {
        FUN_00406c60(DAT_004eb750, 1);
    } else {
        if (DAT_004e60ec != -1) {
            FUN_00406c60(DAT_004eb750, 0);
            DAT_004e5fc4 = 0;
        }
        DAT_004e60ec = -1;
    }
    if (DAT_004e60e8 == 1) {
        DAT_0044e400[index].flags &= ~1;
    }
    if (!action) {
        DAT_004e5fc4 = 0;
    }
}
