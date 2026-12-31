#include "hexplore_types.h"

struct Fun00421c70Entry {
    s32 handle;
    void* buffer;
    u8 pad_08[4];
    u8 flag_0c;
    u8 pad_0d[0xcb];
};

extern struct Fun00421c70Entry DAT_004ea518[];
extern void FUN_00407000(s32 handle);
extern void FUN_00415900(void* buffer);

// @hexplore 0x00421c70
// src: EXE 0x00421c70
s32 FUN_00421c70(s32 index)
{
    if (index != -1 && DAT_004ea518[index].handle != -1) {
        if (DAT_004ea518[index].flag_0c != 0) {
            FUN_00407000(DAT_004ea518[index].handle);
        }
        FUN_00415900(DAT_004ea518[index].buffer);
        DAT_004ea518[index].handle = -1;
        return 0;
    }
    return -1;
}
