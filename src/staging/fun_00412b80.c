#include "hexplore_types.h"

typedef struct Fun00412b80Result {
    s32 item;
    s32 unk_04;
    s32 id;
} Fun00412b80Result;

extern void *DAT_00574a18;
extern s32 DAT_0044c4e4;
extern s32 DAT_0044c4e8;

extern void FUN_00412bd0(void);
extern void FUN_004160a0(void *table, s32 key, Fun00412b80Result *out);
extern s32 FUN_0040a650(s32 handle, s32 id);

// @hexplore 0x00412b80
// src: EXE 0x00412b80
void FUN_00412b80(s32 key)
{
    Fun00412b80Result result;

    FUN_00412bd0();
    FUN_004160a0(DAT_00574a18, key, &result);
    if (result.item != 0 && result.id != -1) {
        DAT_0044c4e8 = FUN_0040a650(DAT_0044c4e4, result.id);
    }
}
