#include "hexplore_types.h"

struct Fun0042e980IoInfo {
    s32 osfhnd;
    u8 osfile;
    u8 reserved_05[3];
};

extern u32 DAT_0058c680;
extern struct Fun0042e980IoInfo* DAT_0058c580[];
extern s32 DAT_004e614c;
extern s32 DAT_004e6150;

// @hexplore 0x0042e980
// src: CRT_LIB osfinfo.obj::__get_osfhandle
s32 crt_get_osfhandle(s32 fh)
{
    if ((u32)fh < DAT_0058c680 &&
        (DAT_0058c580[fh >> 5][fh & 0x1f].osfile & 1)) {
        return DAT_0058c580[fh >> 5][fh & 0x1f].osfhnd;
    }
    DAT_004e614c = 9;
    DAT_004e6150 = 0;
    return -1;
}
