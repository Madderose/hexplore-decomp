#include "hexplore_types.h"

struct Fun00432360IoInfo {
    s32 handle;
    u8 flags;
    u8 pipe_char;
};

extern "C" struct Fun00432360IoInfo* DAT_0058c580[];
extern "C" s32 DAT_0058c680;
extern "C" s32 DAT_004e614c;
extern "C" u32 DAT_004e6150;

extern "C" s32 FUN_0042e100(s32 file, s32 offset, s32 origin);

// Compiled as C++ (extern "C") so MSVC 4.1 emits the original bounds compare order.
// @hexplore 0x00432360
// src: CRT_LIB flength.obj::__filelength
extern "C" s32 crt_filelength(s32 file)
{
    s32 length;
    s32 here;

    if ((u32)file >= (u32)DAT_0058c680
        || !(DAT_0058c580[file >> 5][file & 0x1f].flags & 1)) {
        DAT_004e614c = 9;
        DAT_004e6150 = 0;
        return -1;
    }

    if ((here = FUN_0042e100(file, 0, 1)) == -1) {
        length = -1;
    } else {
        length = FUN_0042e100(file, 0, 2);
        if (here != length) {
            FUN_0042e100(file, here, 0);
        }
    }
    return length;
}
