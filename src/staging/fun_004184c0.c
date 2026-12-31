#include "hexplore_types.h"

typedef struct Object_004184c0 {
    u8 unknown_00[0x0c];
    s32 kind;
} Object_004184c0;

extern void FUN_00418530(Object_004184c0 *object, s32 value, s32 code);

// @hexplore 0x004184c0
// src: EXE 0x004184c0
void FUN_004184c0(Object_004184c0 *object, s32 value)
{
    switch (object->kind) {
    case 1:
    case 8:
        FUN_00418530(object, value, 8);
        break;
    case 2:
        FUN_00418530(object, value, 9);
        break;
    case 4:
        FUN_00418530(object, value, 10);
        break;
    }
}
