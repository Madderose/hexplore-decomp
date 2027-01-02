#include "hexplore_types.h"

typedef void (*Fun0042b150Fn)(void);

extern Fun0042b150Fn DAT_004e6130;
extern Fun0042b150Fn DAT_00440000;
extern Fun0042b150Fn DAT_00440004;
extern Fun0042b150Fn DAT_00440008;
extern Fun0042b150Fn DAT_00440010;
extern void FUN_0042b270(Fun0042b150Fn* begin, Fun0042b150Fn* end);

// @hexplore 0x0042b150
// src: CRT_LIB crt0dat.obj::__cinit
void crt_cinit(void)
{
    if (DAT_004e6130 != 0) {
        DAT_004e6130();
    }
    FUN_0042b270(&DAT_00440008, &DAT_00440010);
    FUN_0042b270(&DAT_00440000, &DAT_00440004);
}
