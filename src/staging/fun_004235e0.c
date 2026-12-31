#include "hexplore_types.h"

typedef struct Fun004235e0Vtbl Fun004235e0Vtbl;
typedef struct Fun004235e0Object {
    Fun004235e0Vtbl* lpVtbl;
} Fun004235e0Object;

struct Fun004235e0Vtbl {
    void* reserved_00[0x0d];
    s32 (__stdcall *method_0x34)(Fun004235e0Object* self, u32 arg);
    void* reserved_38[0x04];
    s32 (__stdcall *method_0x48)(Fun004235e0Object* self);
};

extern s32 DAT_004eba9c;
extern Fun004235e0Object* DAT_004ea444;
extern s32 DAT_004ea448;

// @hexplore 0x004235e0
// src: EXE 0x004235e0
s32 FUN_004235e0(void)
{
    if (DAT_004eba9c == 0 || DAT_004ea444 == 0) {
        return -1;
    }
    DAT_004ea444->lpVtbl->method_0x48(DAT_004ea444);
    DAT_004ea444->lpVtbl->method_0x34(DAT_004ea444, 0);
    DAT_004ea448 = 0;
    DAT_004eba9c = 0;
    return 0;
}
