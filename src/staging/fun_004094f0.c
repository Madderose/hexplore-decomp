#include "hexplore_types.h"

// @sym __ftol 0x0042af6c

typedef struct Fun004094f0Info {
    u8 reserved_000[0xb0];
    f64 position_x;
    f64 position_y;
    s32 value_0c0;
} Fun004094f0Info;

typedef struct Fun004094f0Object {
    u8 reserved_000[0x1dc];
    Fun004094f0Info* info;
    u8 reserved_1e0[0x14];
    s32 x;
    s32 y;
} Fun004094f0Object;

extern s32 DAT_004400c8;
extern s32 DAT_004400cc;
extern s32 DAT_004400d0;
extern s32 DAT_004400d4;

extern s32 FUN_00416b10(void);

// @hexplore 0x004094f0
// src: EXE 0x004094f0
void FUN_004094f0(Fun004094f0Object* obj, s32 mode)
{
    DAT_004400c8 = FUN_00416b10();
    if (mode == 1) {
        DAT_004400cc = obj->x;
        DAT_004400d0 = obj->y;
        DAT_004400d4 = obj->info->value_0c0;
        obj->info->position_x = obj->x;
        obj->info->position_y = obj->y;
    } else {
        DAT_004400c8 = FUN_00416b10();
        DAT_004400cc = (s32)obj->info->position_x;
        DAT_004400d0 = (s32)obj->info->position_y;
        DAT_004400d4 = obj->info->value_0c0;
    }
}
