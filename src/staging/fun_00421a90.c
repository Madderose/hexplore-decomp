#include "hexplore_types.h"

struct Fun00421a90ObjectVtbl {
    void* method_00;
    void* method_04;
    s32 (__stdcall *release)(void* self);
    void* method_0c[15];
    s32 (__stdcall *stop)(void* self);
};

struct Fun00421a90Object {
    struct Fun00421a90ObjectVtbl* vtbl;
};

struct Fun00421a90Slot {
    s32 group_index;
    u8 field_04[0x04];
    struct Fun00421a90Object* obj;
    u8 field_0c[0x14];
};

struct Fun00421a90Entry {
    struct Fun00421a90Object* obj;
    u8 field_04[0x18];
};

extern struct Fun00421a90Object* DAT_004d5e10;
extern struct Fun00421a90Object* DAT_004d5e14;
// @sym _DAT_004eaec8 0x004eaec8
extern struct Fun00421a90Slot DAT_004eaec8[8];
extern struct Fun00421a90Entry DAT_004ea604[80];

// @hexplore 0x00421a90
// src: EXE 0x00421a90
s32 FUN_00421a90(void)
{
    s32 i;

    if (DAT_004d5e10 != 0) {
        for (i = 0; i < 8; i++) {
            if (DAT_004eaec8[i].obj != 0) {
                if (DAT_004eaec8[i].obj->vtbl->stop(DAT_004eaec8[i].obj) == 0) {
                    DAT_004eaec8[i].obj->vtbl->release(DAT_004eaec8[i].obj);
                }
            }
        }
        for (i = 0; i < 80; i++) {
            if (DAT_004ea604[i].obj != 0) {
                DAT_004ea604[i].obj->vtbl->release(DAT_004ea604[i].obj);
            }
        }
        if (DAT_004d5e14 != 0) {
            if (DAT_004d5e14->vtbl->release(DAT_004d5e14) == 0) {
                DAT_004d5e14 = 0;
                if (DAT_004d5e10->vtbl->release(DAT_004d5e10) == 0) {
                    DAT_004d5e10 = 0;
                    return 0;
                }
                return -1;
            }
        }
    }
    return -1;
}
