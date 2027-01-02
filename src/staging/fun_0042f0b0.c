#include "hexplore_types.h"

struct Fun0042f0b0Entry {
    s32 key;
    u8 reserved_04[0x08];
};

extern struct Fun0042f0b0Entry DAT_004e67a0[];
extern s32 DAT_004e6820;

// @hexplore 0x0042f0b0
// src: CRT_LIB winxfltr.obj::_xcptlookup
struct Fun0042f0b0Entry* crt_xcptlookup(s32 key)
{
    struct Fun0042f0b0Entry* entry = DAT_004e67a0;
    do {
        if (entry->key == key) {
            break;
        }
        entry++;
    } while (entry < &DAT_004e67a0[DAT_004e6820]);
    return entry->key == key ? entry : 0;
}
