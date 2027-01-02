#include "hexplore_types.h"

struct Fun00415750Entry {
    s32 handle;
    u8 reserved_04[0x06];
    s16 active;
};

extern "C" {
extern struct Fun00415750Entry *DAT_0044cdac;
extern s32 DAT_0044cdb0;
extern s32 DAT_0044cdb4;
extern s32 DAT_0044cdb8;
extern s32 DAT_0044cdbc;
extern s32 DAT_0044cdc0;
extern s32 DAT_0044cdc4;
extern s32 DAT_0044cdc8;

extern void FUN_00415900(s32 handle);
extern void FUN_004169f0(s32 code);
extern void FUN_0042bb60(void *ptr);
}

static inline void release_entry(struct Fun00415750Entry *entry, s32 *notified)
{
    if (entry->active != 0) {
        FUN_00415900(entry->handle);
        if (!*notified) {
            FUN_004169f0(2);
            *notified = 1;
        }
    }
}

// @hexplore 0x00415750
// src: EXE 0x00415750
extern "C" void FUN_00415750(void)
{
    struct Fun00415750Entry *entry;
    s32 notified = 0;
    s32 i;

    if (DAT_0044cdac != 0) {
        entry = DAT_0044cdac;
        for (i = 0; i < 2000; i++, entry++) {
            release_entry(entry, &notified);
        }
        FUN_0042bb60(DAT_0044cdac);
        DAT_0044cdb0 = 0;
        DAT_0044cdb4 = 0;
        DAT_0044cdb8 = 0;
        DAT_0044cdc0 = 0;
        DAT_0044cdc4 = 0;
        DAT_0044cdbc = 0;
        DAT_0044cdc8 = 0;
    }
}
