#include "hexplore_types.h"

typedef struct Fun00425840Object {
    u8 unknown_00[0x38];
    void* field_38;
} Fun00425840Object;

extern void FUN_00415900(void* ptr);

// @hexplore 0x00425840
// src: EXE 0x00425840
void FUN_00425840(Fun00425840Object* object)
{
    if (object != 0 && object->field_38 != 0) {
        FUN_00415900(object->field_38);
        object->field_38 = 0;
    }
}
