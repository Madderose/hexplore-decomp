#include "hexplore_types.h"

typedef struct Fun00422bb0Vtbl Fun00422bb0Vtbl;
typedef struct Fun00422bb0Object {
    Fun00422bb0Vtbl* lpVtbl;
} Fun00422bb0Object;

struct Fun00422bb0Vtbl {
    void* reserved[0x0f];
    s32 (__stdcall *method_0x3c)(Fun00422bb0Object* self, u32 arg);
};

struct Fun00422bb0Entry {
    Fun00422bb0Object* obj;
    u8 reserved_04[0x11];
    u8 flags;
    u8 reserved_16;
    u8 param;
    u8 reserved_18[0x08];
};

extern s32 DAT_004d5e10;
extern struct Fun00422bb0Entry DAT_004eaed0[8];

// @hexplore 0x00422bb0
// src: EXE 0x00422bb0
s32 FUN_00422bb0(void)
{
    struct Fun00422bb0Entry* entry;

    if (DAT_004d5e10 != 0) {
        for (entry = DAT_004eaed0; entry < &DAT_004eaed0[8]; entry++) {
            if (entry->obj != 0 && (entry->flags & 2)) {
                entry->obj->lpVtbl->method_0x3c(entry->obj, entry->param);
            }
        }
    }
    return 1;
}
