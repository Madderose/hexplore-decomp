#include "hexplore_types.h"

typedef struct Fun0040a8d0Entry {
    s32 field_00;
    s32 field_04;
    u8 reserved_08[0x3c8];
} Fun0040a8d0Entry;

extern s32 DAT_004e5fe4;
extern Fun0040a8d0Entry DAT_0044e6b0[];

extern s32 FUN_00419900(s32 id, u32 flags, s32 key);
extern void FUN_00422970(s32 handle);
extern s32 FUN_0040a600(s32 first, s32 second, s32 third, s32 fourth);
extern s32 FUN_00422a10(s32 handle, s32 value);

// @hexplore 0x0040a8d0
// src: EXE 0x0040a8d0
void FUN_0040a8d0(s32 id, s32 *handle_ptr, s32 arg2, s32 arg3)
{
    s32 index;
    s32 result;

    index = FUN_00419900(id, 8, DAT_004e5fe4);
    if (index == -1 && *handle_ptr != -1) {
        FUN_00422970(*handle_ptr);
        *handle_ptr = -1;
        return;
    }
    result = FUN_0040a600(DAT_0044e6b0[index].field_00, DAT_0044e6b0[index].field_04, arg2, arg3);
    if (result == -1) {
        FUN_00422970(*handle_ptr);
        *handle_ptr = -1;
        return;
    }
    if (FUN_00422a10(*handle_ptr, result) == -1) {
        *handle_ptr = -1;
    }
}
