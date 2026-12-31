#include "hexplore_types.h"

typedef struct {
    LPCSTR item;
    s32 unk4;
    s32 unk8;
} Lookup_00412db0;

// @sym _DAT_00574a18 0x00574a18
extern void *DAT_00574a18;

extern void FUN_004160a0(void *table, s32 key, Lookup_00412db0 *out);
extern BOOL FUN_00416e10(LPCSTR src, LPSTR dst);

// @hexplore 0x00412db0
// src: EXE 0x00412db0
s32 FUN_00412db0(s32 key, char *dest)
{
    Lookup_00412db0 found;

    *dest = 0;
    FUN_004160a0(DAT_00574a18, key, &found);
    if (found.item) {
        FUN_00416e10(found.item, dest);
        return 1;
    }
    return 0;
}
