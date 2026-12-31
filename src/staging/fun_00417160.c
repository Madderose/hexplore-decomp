#include "hexplore_types.h"

struct Fun00417160Entry {
    u32 flags;
    u32 subflags;
    s32 field_08;
    u8 pad_0c[0x77];
    u8 field_83;
    u8 field_84;
    u8 pad_85[3];
};

struct Fun00417160Context {
    u8 pad_00[0x50];
    struct Fun00417160Entry* entries;
    s32 entry_count;
};

extern s32 DAT_004e5db8;
extern s32 DAT_004e5dc0;
extern void FUN_00423a50(struct Fun00417160Context* ctx, s32 mode,
                         s32 field_08, u32 value);

// @hexplore 0x00417160
// src: EXE 0x00417160
void FUN_00417160(struct Fun00417160Context* ctx, struct Fun00417160Entry* entry)
{
    s32 count;
    u32 value;

    if (entry == 0) {
        count = ctx->entry_count;
        entry = ctx->entries;
    } else {
        count = 1;
    }

    if (entry == 0 || count <= 0) {
        return;
    }

    while (count > 0) {
        if (entry->flags != 0) {
            if ((entry->flags & 2) != 0) {
                value = entry->field_84;
                if ((entry->subflags & 0x20) != 0) {
                    DAT_004e5db8++;
                }
                if ((entry->subflags & 0x40) != 0) {
                    DAT_004e5dc0++;
                }
            } else {
                value = entry->field_83;
            }
            FUN_00423a50(ctx, 2, entry->field_08, value);
        }
        entry++;
        count--;
    }
}
