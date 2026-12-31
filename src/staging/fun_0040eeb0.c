#include "hexplore_types.h"

struct Fun0040eeb0Object {
    u8 reserved_00[0x20];
    u16 field_20;
};

extern void FUN_00412940(s32 value);

// @hexplore 0x0040eeb0
// src: EXE 0x0040eeb0
void FUN_0040eeb0(const struct Fun0040eeb0Object* object)
{
    FUN_00412940(object->field_20);
}
