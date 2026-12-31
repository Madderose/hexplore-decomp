#include "hexplore_types.h"

struct Fun004227d0ObjectVtbl {
    void* method_00;
    void* method_04;
    s32 (__stdcall *release)(void* self);
    void* method_0c[15];
    s32 (__stdcall *stop)(void* self);
};

struct Fun004227d0Object {
    struct Fun004227d0ObjectVtbl* vtbl;
};

struct Fun004227d0Slot {
    s32 group_index;
    u8 field_04[0x04];
    struct Fun004227d0Object* obj;
    u8 field_0c[0x0c];
    s32 handle;
    u8 field_1c;
    u8 flags;
    u8 field_1e[0x02];
};

struct Fun004227d0Group {
    s32 count;
    u8 field_04[0x18];
};

extern s32 DAT_004d5e10;
// @sym _DAT_004eaec8 0x004eaec8
extern struct Fun004227d0Slot DAT_004eaec8[8];
extern struct Fun004227d0Group DAT_004ea614[];

// @hexplore 0x004227d0
// src: EXE 0x004227d0
s32 FUN_004227d0(void)
{
    s32 i;

    if (DAT_004d5e10 != 0) {
        for (i = 0; i < 8; i++) {
            if (DAT_004eaec8[i].obj != 0 && (DAT_004eaec8[i].flags & 1) == 0) {
                if (DAT_004eaec8[i].obj->vtbl->stop(DAT_004eaec8[i].obj) == 0) {
                    if (DAT_004eaec8[i].obj->vtbl->release(DAT_004eaec8[i].obj) == 0) {
                        DAT_004eaec8[i].obj = 0;
                        DAT_004eaec8[i].handle = -1;
                        DAT_004ea614[DAT_004eaec8[i].group_index].count--;
                    } else {
                        return -1;
                    }
                } else {
                    return -1;
                }
            }
        }
        return 0;
    }

    return -1;
}
