#include "hexplore_types.h"

struct Fun0041e120Entry {
    u32 flags;
    u8 unknown_004[0x1dc - 0x004];
    s32 id;
    u8 unknown_1e0[0x2b0 - 0x1e0];
    s32 key_2b0;
    s32 key_2b4;
    u8 unknown_2b8[0x3d0 - 0x2b8];
};

extern struct Fun0041e120Entry DAT_0044e400[4];

/*
 * The inline helper shape matters: MSVC 4.1 only allocates the original
 * pointer and counter registers when the pointer arrives as a parameter.
 */
static __inline s32 has_matching_entry(struct Fun0041e120Entry* entry, s32 id,
                                       s32 key_2b0, s32 key_2b4)
{
    s32 i = 0;

    do {
        if (entry->flags != 0 &&
            entry->id == id &&
            entry->key_2b0 == key_2b0 &&
            entry->key_2b4 == key_2b4) {
            return 1;
        }
        entry++;
        i++;
    } while (i < 4);
    return 0;
}

// @hexplore 0x0041e120
// src: EXE 0x0041e120
s32 FUN_0041e120(s32 id, s32 key_2b0, s32 key_2b4)
{
    return has_matching_entry(DAT_0044e400, id, key_2b0, key_2b4);
}
