#include "hexplore_types.h"

struct Fun0040cbd0Slot {
    s32 active;
    u8 reserved_04[0x68];
};

struct Fun0040cbd0Object {
    u8 reserved_00[0x2218];
    struct Fun0040cbd0Slot slots[300];
};

extern void FUN_0040ca60(struct Fun0040cbd0Slot* slot);

// @hexplore 0x0040cbd0
// src: EXE 0x0040cbd0
void FUN_0040cbd0(struct Fun0040cbd0Object* object)
{
    struct Fun0040cbd0Slot* slot = object->slots;
    s32 count = 300;

    do {
        if (slot->active != 0) {
            FUN_0040ca60(slot);
        }
        slot++;
    } while (--count);
}
