#include "hexplore_types.h"

struct Fun00422860Object;

struct Fun00422860Vtable {
    void* reserved_00[9];
    s32 (__stdcall* method_24)(struct Fun00422860Object* self, u32* status);
    void* reserved_28[6];
    s32 (__stdcall* method_40)(struct Fun00422860Object* self, s32 value);
};

struct Fun00422860Object {
    const struct Fun00422860Vtable* vtable;
};

struct Fun00422860Entry {
    struct Fun00422860Object* object;
    u32 start_time;
    u32 end_time;
    s32 mode;
    u8 reserved_10[0x10];
};

extern s32 DAT_004d5e10;
extern struct Fun00422860Entry DAT_004eaed0[8];
extern s32 DAT_004d5e28[];

extern u32 FUN_00416b10(void);

// @hexplore 0x00422860
// src: EXE 0x00422860
void FUN_00422860(void)
{
    struct Fun00422860Entry* entry;
    u32 status;
    u32 start;
    s32 position;

    if (DAT_004d5e10 == 0) {
        return;
    }
    for (entry = DAT_004eaed0; entry < &DAT_004eaed0[8]; entry++) {
        if (entry->object != 0 &&
            entry->object->vtable->method_24(entry->object, &status) == 0 &&
            (status & 1)) {
            if (entry->mode == 5) {
                start = entry->start_time;
                position = (FUN_00416b10() - start) * 200 / (entry->end_time - start) - 100;
                if (position > 100) {
                    position = 100;
                }
                entry->object->vtable->method_40(entry->object,
                    position > 0 ? DAT_004d5e28[position] : -DAT_004d5e28[-position]);
            } else if (entry->mode == 6) {
                start = entry->start_time;
                position = 100 - (FUN_00416b10() - start) * 200 / (entry->end_time - start);
                if (position < -100) {
                    position = -100;
                }
                entry->object->vtable->method_40(entry->object,
                    position > 0 ? DAT_004d5e28[position] : -DAT_004d5e28[-position]);
            }
        }
    }
}
