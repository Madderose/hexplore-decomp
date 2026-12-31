#include "hexplore_types.h"

struct Fun00422970Object;

struct Fun00422970Vtable {
    void* reserved_00[2];
    u32 (__stdcall* release)(struct Fun00422970Object* self);
    void* reserved_0c[15];
    s32 (__stdcall* method_48)(struct Fun00422970Object* self);
};

struct Fun00422970Object {
    const struct Fun00422970Vtable* vtable;
};

/*
 * The sample index sits 8 bytes before each object pointer. It is declared as
 * a second view of the same table so the loop walks from the object member.
 */
struct Fun00422970Slot {
    struct Fun00422970Object* object;
    u8 unknown_04[0x0c];
    s32 handle;
    u8 unknown_14[0x0c];
};

struct Fun00422970Link {
    s32 sample;
    u8 unknown_04[0x1c];
};

struct Fun00422970Sample {
    s32 active_count;
    u8 unknown_04[0x18];
};

extern s32 DAT_004d5e10;
extern struct Fun00422970Link DAT_004eaec8[8];
extern struct Fun00422970Slot DAT_004eaed0[8];
extern struct Fun00422970Sample DAT_004ea614[];

// @hexplore 0x00422970
// src: EXE 0x00422970
s32 FUN_00422970(s32 handle)
{
    s32 i;

    if (DAT_004d5e10 != 0) {
        for (i = 0; i < 8; i++) {
            if (DAT_004eaed0[i].handle == handle &&
                DAT_004eaed0[i].object->vtable->method_48(DAT_004eaed0[i].object) == 0) {
                if (DAT_004eaed0[i].object->vtable->release(DAT_004eaed0[i].object) == 0) {
                    DAT_004eaed0[i].object = 0;
                    DAT_004eaed0[i].handle = -1;
                    DAT_004ea614[DAT_004eaec8[i].sample].active_count--;
                    return 0;
                }
                return -1;
            }
        }
        return 0;
    }
    return -1;
}
