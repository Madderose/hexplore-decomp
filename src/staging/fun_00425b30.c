#include "hexplore_types.h"

struct Fun00425b30Record {
    s32 value;
    u8 reserved_04[0x38];
};

struct Fun00425b30Request {
    u32 reserved_00;
    s32 index;
    u32 reserved_08;
    s32 result;
};

extern struct Fun00425b30Record DAT_004d7110[];

// @hexplore 0x00425b30
// src: EXE 0x00425b30
s32 FUN_00425b30(void* unused, const struct Fun00425b30Request* request)
{
    if (DAT_004d7110[request->index].value != -1) {
        return request->result;
    }
    return -1;
}
