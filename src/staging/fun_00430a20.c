#include "hexplore_types.h"

struct Fun00430a20IoInfo {
    s32 osfhnd;
    u8 osfile;
    u8 pipech;
    u8 reserved_06[2];
};

extern s32 DAT_0058c680;
extern struct Fun00430a20IoInfo* DAT_0058c580[];
extern s32 DAT_004e614c;

/* Inline accessor matches CRT _osfile(fd) and breaks the /O2 cmp operand tie. */
static __inline u8* get_osfile(s32 fd)
{
    return &DAT_0058c580[fd >> 5][fd & 0x1f].osfile;
}

// @hexplore 0x00430a20
// src: CRT_LIB setmode.obj::__setmode
s32 crt_setmode(s32 fd, s32 mode)
{
    u8* osfile;
    s32 old_mode;

    if ((u32)fd < (u32)DAT_0058c680) {
        osfile = get_osfile(fd);
        if (*osfile & 0x01) {
            old_mode = *osfile & 0x80;
            if (mode == 0x8000) {
                *osfile &= (u8)~0x80;
            } else if (mode == 0x4000) {
                *osfile |= 0x80;
            } else {
                DAT_004e614c = 0x16;
                return -1;
            }
            return old_mode ? 0x4000 : 0x8000;
        }
    }
    DAT_004e614c = 0x09;
    return -1;
}
