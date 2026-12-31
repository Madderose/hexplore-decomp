#include "hexplore_types.h"

extern void FUN_00416470(void** ptr);

extern void* DAT_00573a18;
extern void* DAT_00574228;
extern void* DAT_005759f8;
extern void* DAT_00575a28;
extern void* DAT_00575a58;

// @hexplore 0x00411f30
// src: EXE 0x00411f30
void FUN_00411f30(void)
{
    FUN_00416470(&DAT_005759f8);
    FUN_00416470(&DAT_00575a58);
    FUN_00416470(&DAT_00575a28);
    FUN_00416470(&DAT_00573a18);
    FUN_00416470(&DAT_00574228);
}
