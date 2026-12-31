#include "hexplore_types.h"

struct Fun00406c20Object {
    void* field_00;
    void* field_04;
    u8 field_08[0x18];
    void* field_20;
};

extern void FUN_004117b0(void* handle);
extern void FUN_00420e60(void* handle);

// @hexplore 0x00406c20
// src: EXE 0x00406c20
void FUN_00406c20(struct Fun00406c20Object* object)
{
    if (object->field_04 != 0) {
        FUN_004117b0(object->field_04);
    }
    object->field_00 = 0;
    object->field_04 = 0;
    if (object->field_20 != 0) {
        FUN_00420e60(object->field_20);
    }
}
