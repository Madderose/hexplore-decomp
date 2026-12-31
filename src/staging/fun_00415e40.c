#include "hexplore_types.h"

/* CRT float-to-integer helper emitted for the (s32) casts. */
// @sym __ftol 0x0042af6c

/* Read-only 0.0 and 1.0 pool entries, bound by address. */
extern const f64 DAT_0043e0b0;
extern const f64 DAT_0043e0b8;

// @hexplore 0x00415e40
// src: EXE 0x00415e40
s32 FUN_00415e40(f64 value)
{
    if (value < DAT_0043e0b0) {
        return (s32)(value + DAT_0043e0b8);
    }
    return (s32)value;
}
