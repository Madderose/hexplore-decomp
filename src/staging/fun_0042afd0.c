#include "hexplore_types.h"

typedef void (*Fun0042afd0Callback)(void);

// @sym _FUN_0042c1d0 0x0042c1d0
extern void FUN_0042c1d0(void);
// @sym _FUN_0042c250 0x0042c250
extern void FUN_0042c250(void);
// @sym _FUN_0042c160 0x0042c160
extern void FUN_0042c160(void);
// @sym _FUN_0042c230 0x0042c230
extern void FUN_0042c230(void);
// @sym _FUN_0042c5f0 0x0042c5f0
extern void FUN_0042c5f0(void);

extern Fun0042afd0Callback DAT_004e61b8;
extern Fun0042afd0Callback DAT_004e61bc;
extern Fun0042afd0Callback DAT_004e61c0;
extern Fun0042afd0Callback DAT_004e61c4;
extern Fun0042afd0Callback DAT_004e61c8;
extern Fun0042afd0Callback DAT_004e61cc;

// @hexplore 0x0042afd0
// src: CRT_LIB fpinit.obj::__cfltcvt_init
void crt_cfltcvt_init(void)
{
    DAT_004e61bc = FUN_0042c1d0;
    DAT_004e61c0 = FUN_0042c250;
    DAT_004e61c4 = FUN_0042c160;
    DAT_004e61c8 = FUN_0042c230;
    DAT_004e61b8 = FUN_0042c5f0;
    DAT_004e61cc = FUN_0042c5f0;
}
