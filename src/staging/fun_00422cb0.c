#include "hexplore_types.h"

struct Fun00422cb0Object;

struct Fun00422cb0Vtable {
    void* reserved_00[2];
    u32 (__stdcall* release)(struct Fun00422cb0Object* self);
    void* reserved_0c[15];
    s32 (__stdcall* method_48)(struct Fun00422cb0Object* self);
};

struct Fun00422cb0Object {
    const struct Fun00422cb0Vtable* vtable;
};

extern s32 DAT_004d5e10;
extern struct Fun00422cb0Object* DAT_004ea444;

// @hexplore 0x00422cb0
// src: EXE 0x00422cb0
s32 FUN_00422cb0(void)
{
    if (DAT_004d5e10 != 0 && DAT_004ea444 != 0) {
        DAT_004ea444->vtable->method_48(DAT_004ea444);
        DAT_004ea444->vtable->release(DAT_004ea444);
        return 0;
    }
    return -1;
}
