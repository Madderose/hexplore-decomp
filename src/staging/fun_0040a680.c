#include "hexplore_types.h"

typedef struct Fun0040a680Entry {
    s32 field_00;
    s32 field_04;
    u8 reserved_08[0x3c8];
} Fun0040a680Entry;

extern s32 DAT_004e5fe4;
extern Fun0040a680Entry DAT_0044e6b0[];

extern s32 FUN_00422ac0(s32 handle);
extern s32 FUN_00419900(s32 id, u32 flags, s32 key);
extern void FUN_00422970(s32 handle);
extern s32 FUN_0040a600(s32 first, s32 second, s32 third, s32 fourth);
extern s32 FUN_00421da0(s32 arg1, s32 arg2, s32 result);

// @hexplore 0x0040a680
// src: EXE 0x0040a680
void FUN_0040a680(s32 id, s32 arg1, s32 arg2, s32 *handle_ptr, s32 arg4, s32 arg5, s32 mode)
{
    s32 local_handle;
    s32 index;
    s32 result;

    if (handle_ptr == 0) {
        local_handle = -1;
        handle_ptr = &local_handle;
    }
    if (mode == 2) {
        *handle_ptr = FUN_00422ac0(*handle_ptr);
        if (*handle_ptr != -1) {
            return;
        }
    }
    index = FUN_00419900(id, 8, DAT_004e5fe4);
    if (index == -1 && *handle_ptr != -1) {
        FUN_00422970(*handle_ptr);
        *handle_ptr = -1;
        return;
    }
    result = FUN_0040a600(DAT_0044e6b0[index].field_00, DAT_0044e6b0[index].field_04, arg4, arg5);
    if (result != -1) {
        if (*handle_ptr != -1 && mode == 0) {
            FUN_00422970(*handle_ptr);
        }
        *handle_ptr = FUN_00421da0(arg1, arg2, result);
    }
}
