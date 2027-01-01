#include "hexplore_types.h"

typedef struct Fun00414a70Target {
    u8 reserved_00[0xb0];
    f64 value_x;
    f64 value_y;
} Fun00414a70Target;

typedef struct Fun00414a70Entry {
    u8 reserved_000[0x1f4];
    s32 value_x;
    s32 value_y;
    u8 reserved_1fc[0x1d4];
} Fun00414a70Entry;

// @sym _DAT_0044e400 0x0044e400
extern s32 DAT_004e5f6c;
extern s32 DAT_004e5f70;
extern s32 DAT_004e5f74;
extern s32 DAT_004e5fc4;
extern Fun00414a70Target *DAT_004dbcf4;
extern Fun00414a70Entry DAT_0044e400[];

extern void FUN_0040c1f0(Fun00414a70Target *target, s32 x, s32 y);
extern s32 FUN_00416b10(void);
extern void FUN_0040c230(Fun00414a70Target *target, s32 x, s32 y, s32 mode);

// @hexplore 0x00414a70
// src: EXE 0x00414a70
void FUN_00414a70(s32 index, s32 cell_x, s32 cell_y)
{
    DAT_004e5f74 = 0;
    FUN_0040c1f0(DAT_004dbcf4, DAT_0044e400[index].value_x, DAT_0044e400[index].value_y);
    DAT_004e5f6c = FUN_00416b10();
    DAT_004e5f70 = 2;
    FUN_0040c230(DAT_004dbcf4, cell_x * 8, cell_y * 8, 1);
    DAT_004e5fc4 = 0;
    DAT_004dbcf4->value_x = cell_x * 8;
    DAT_004dbcf4->value_y = cell_y * 8;
}
