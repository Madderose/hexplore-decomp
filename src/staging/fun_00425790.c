#include "hexplore_types.h"

extern void* DAT_004d70e0;
extern void* DAT_004d70e4;
extern void FUN_00420e60(void* obj);
extern void FUN_004117b0(void* obj);

// @hexplore 0x00425790
// src: EXE 0x00425790
void FUN_00425790(void)
{
    if (DAT_004d70e0 != 0) {
        FUN_00420e60(DAT_004d70e0);
        DAT_004d70e0 = 0;
    }
    if (DAT_004d70e4 != 0) {
        FUN_004117b0(DAT_004d70e4);
        DAT_004d70e4 = 0;
    }
}
