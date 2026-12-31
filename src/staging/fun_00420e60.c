#include "hexplore_types.h"

struct Fun00420e60Object {
    u8 unknown_00[0x18];
    void* data;
};

extern void FUN_00415900(void* ptr);

// @hexplore 0x00420e60
// src: EXE 0x00420e60
void FUN_00420e60(struct Fun00420e60Object* object)
{
    if (object != 0) {
        if (object->data != 0) {
            FUN_00415900(object->data);
        }
        FUN_00415900(object);
    }
}
