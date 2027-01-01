#include "hexplore_types.h"

typedef struct Fun00417900Object {
    u32 flags;
    u32 flags_04;
    u8 unknown_08[0x08];
    s32 field_10;
    u8 unknown_14[0x04];
    u32 state;
    s32 field_1c;
    s32 value;
    s32 total;
    u8 unknown_28[0x10];
    s32 anim_38;
    u8 field_3c[0x04];
    s32 anim_40;
    u8 unknown_44[0x16];
    s16 limit;
    s16 step;
    u8 unknown_5e[0x16];
    s16 threshold;
} Fun00417900Object;

extern s32 DAT_004e5dac;
extern void FUN_0040a680(s32 context, s32 value, s32 kind, void *data,
                         s32 first, s32 second, s32 flags);
extern s32 FUN_00416d70(void);

// @hexplore 0x00417900
// src: EXE 0x00417900
void FUN_00417900(s32 context, Fun00417900Object *object, s32 delta, s32 first, s32 second)
{
    if (object->flags == 0) {
        return;
    }
    if ((object->flags & 1) && (object->flags_04 & 1)) {
        return;
    }
    object->value += delta;
    if (object->value < 0) {
        object->value = 0;
    }
    if (!(object->state & 4)) {
        if (object->limit <= object->value) {
            object->total += object->step;
            object->state |= 4;
        }
    } else {
        if (object->limit > object->value) {
            object->total -= object->step;
            object->state &= ~4;
        }
    }
    if (first == -1) {
        return;
    }
    if (object->threshold <= object->total) {
        if ((object->flags & 2) && object->anim_38 != -1) {
            FUN_0040a680(context, DAT_004e5dac, object->anim_38, object->field_3c,
                         first, second, 0);
        }
    } else {
        if ((object->flags & 1) && object->anim_40 != -1 &&
            object->field_10 * 100 + object->field_1c < FUN_00416d70()) {
            FUN_0040a680(context, DAT_004e5dac, object->anim_40, object->field_3c,
                         first, second, 0);
        }
    }
}
