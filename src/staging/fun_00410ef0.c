#include "hexplore_types.h"

struct Fun00410ef0Object {
    u8 reserved_00[0xd0];
    u8 state_d0[8];
    s32 result_d8;
};

struct Fun00410ef0Entry {
    struct Fun00410ef0Object *owner;
    u8 reserved_04[0x0c];
    s32 handle;
    s16 x;
    s16 y;
    u8 reserved_18[0x0c];
    u8 state;
    u8 reserved_25[3];
};

extern struct Fun00410ef0Entry DAT_0044b120[60];
extern s32 FUN_00411050(u8 *state, struct Fun00410ef0Entry *entry, s32 is_owner);
extern void FUN_0040a8d0(struct Fun00410ef0Object *object, s32 *handle, s32 x, s32 y);

// @hexplore 0x00410ef0
// src: EXE 0x00410ef0
void FUN_00410ef0(struct Fun00410ef0Object *object, u32 flags)
{
    struct Fun00410ef0Entry *entry = DAT_0044b120;
    s32 count = 60;

    do {
        if (entry->state == 2) {
            if (entry->owner == object && (flags & 1)) {
                object->result_d8 = FUN_00411050(object->state_d0, entry, 1);
            } else {
                object->result_d8 = FUN_00411050(object->state_d0, entry, 0);
            }
            if (entry->handle != -1) {
                FUN_0040a8d0(object, &entry->handle, entry->x >> 4, entry->y >> 4);
            }
        }
        entry++;
    } while (--count != 0);
}
