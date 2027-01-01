#include "hexplore_types.h"
#include <string.h>

// @sym __ftol 0x0042af6c

typedef struct Fun004149e0Context {
    u8 reserved_00[0xb0];
    f64 field_b0;
    f64 field_b8;
} Fun004149e0Context;

extern Fun004149e0Context *DAT_004dbcf4;
extern s32 DAT_004e5f74;
extern s32 DAT_004e5f70;
extern s32 DAT_004e5f6c;
extern void *DAT_004eb77c;

extern void FUN_0040c0a0(Fun004149e0Context *ctx);
extern u8 *FUN_00416850(void);
extern void FUN_004168b0(void);
extern s32 FUN_00416b10(void);
extern void FUN_0040c230(Fun004149e0Context *ctx, s32 first, s32 second, s32 third);

// @hexplore 0x004149e0
// src: EXE 0x004149e0
void FUN_004149e0(void)
{
    u8 *surface;

    FUN_0040c0a0(DAT_004dbcf4);
    DAT_004e5f74 = 1;
    DAT_004e5f70 = 0;
    surface = FUN_00416850();
    memcpy(DAT_004eb77c, surface + 0xe100, 0x2ee00);
    FUN_004168b0();
    DAT_004e5f6c = FUN_00416b10();
    DAT_004e5f70 = 2;
    FUN_0040c230(DAT_004dbcf4, (s32)DAT_004dbcf4->field_b0, (s32)DAT_004dbcf4->field_b8, 0);
}
