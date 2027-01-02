#include "hexplore_types.h"

struct Fun00414890Entry {
    u32 flags;
    u8 reserved_004[0x04];
    s32 base_value;
    u8 reserved_00c[0x04];
    s32 key;
    u8 reserved_014[0x1a4];
    s32 current_value;
    u8 reserved_1bc[0x0c];
    s32 priority;
    u8 reserved_1cc[0x10];
    s32 id;
    u8 reserved_1e0[0x1f0];
};

extern struct Fun00414890Entry DAT_0044e400[4];

extern s32 FUN_00419900(s32 expected_id, u32 flag_mask, s32 expected_key);
extern s32 FUN_00419990(s32 index, u32 flag_bits, s32 expected_key);
extern void FUN_004199e0(s32 index, u32 clear_mask, s32 expected_id);

// @hexplore 0x00414890
// src: EXE 0x00414890
void FUN_00414890(s32 key, s32 select_mask)
{
    s32 i;
    s32 current;
    struct Fun00414890Entry *entry;
    s32 found;
    s32 best_priority;
    s32 best_index;

    current = FUN_00419900(0, 8, key);
    i = 0;
    entry = DAT_0044e400;
    found = 0;
    best_priority = -1;
    best_index = -1;
    do {
        if (select_mask & 1) {
            if (i == current) {
                found = 1;
            } else {
                FUN_00419990(i, 4, key);
                if (found == 0 && best_priority < entry->priority) {
                    best_priority = entry->priority;
                    best_index = i;
                }
            }
        } else if ((entry->flags & 1) && entry->key == key &&
                   DAT_0044e400[current].id == entry->id) {
            FUN_004199e0(i, 0xc, key);
            entry->current_value = entry->base_value;
        }
        entry++;
        select_mask >>= 1;
        i++;
    } while (i < 4);
    if (found == 0) {
        FUN_00419990(best_index, 0xc, key);
    }
    current = FUN_00419900(0, 8, key);
    entry = DAT_0044e400;
    if (current != -1) {
        DAT_0044e400[current].current_value = DAT_0044e400[current].base_value;
        for (i = 0; i < 4; i++, entry++) {
            if ((entry->flags & 1) && entry->key == key && (entry->flags & 4)) {
                entry->current_value = DAT_0044e400[current].base_value;
            }
        }
    }
}
