#include "hexplore_types.h"

typedef struct Fun00429a70Object {
    u8 unknown_000[4];
    s32 active;
    u8 unknown_008[0xf0];
    s32 field_0f8;
    u8 unknown_0fc[4];
    void* buffer;
} Fun00429a70Object;

extern void FUN_00425840(Fun00429a70Object* object);
extern void FUN_00415900(void* buffer);

// @hexplore 0x00429a70
// src: EXE 0x00429a70
void FUN_00429a70(Fun00429a70Object* object)
{
    if (object != 0 && object->active != 0) {
        FUN_00425840(object);
        if (object->buffer != 0) {
            FUN_00415900(object->buffer);
        }
        object->buffer = 0;
        object->field_0f8 = -1;
        object->active = 0;
    }
}
