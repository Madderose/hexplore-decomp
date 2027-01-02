#include "hexplore_types.h"

typedef struct Fun004168b0Vtbl Fun004168b0Vtbl;
typedef struct Fun004168b0Object {
    Fun004168b0Vtbl* lpVtbl;
} Fun004168b0Object;

struct Fun004168b0Vtbl {
    void* reserved[0x20];
    s32 (__stdcall *method_0x80)(Fun004168b0Object* self, void* arg);
};

extern Fun004168b0Object* DAT_0044e0fc;
extern void* DAT_0044e15c;

// @hexplore 0x004168b0
// src: EXE 0x004168b0
void ddraw_unlock_back_surface(void)
{
    DAT_0044e0fc->lpVtbl->method_0x80(DAT_0044e0fc, DAT_0044e15c);
    DAT_0044e15c = 0;
}
