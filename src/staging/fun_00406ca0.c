#include "hexplore_types.h"

typedef struct Fun00406ca0Frame {
    s32 image;
    u8 reserved_04[0x0c];
    s32 offset;
    s32 duration;
    u8 reserved_18[0x04];
} Fun00406ca0Frame;

typedef struct Fun00406ca0Anim {
    u32 flags;
    s32 frame_count;
    u8 reserved_08[0x04];
    Fun00406ca0Frame frames[1];
} Fun00406ca0Anim;

typedef struct Fun00406ca0Data {
    u8 reserved_00[0x20];
    u32 anim_table_offset;
} Fun00406ca0Data;

typedef struct Fun00406ca0State {
    u8 reserved_00[0x04];
    Fun00406ca0Data *data;
    s32 anim;
    s32 next_anim;
    s32 frame;
    s32 offset;
    s32 unknown_18;
    s32 last_time;
} Fun00406ca0State;

typedef struct Fun00406ca0Target {
    u8 reserved_00[0x08];
    s32 result;
} Fun00406ca0Target;

extern s32 FUN_00416b50(void);
extern s32 FUN_00407140(Fun00406ca0Target *target, Fun00406ca0Data *data, s32 image,
                        s32 first_value, s32 second_value, s32 third_value, s32 offset);

// @hexplore 0x00406ca0
// src: EXE 0x00406ca0
void FUN_00406ca0(Fun00406ca0State *state, Fun00406ca0Target *target,
                  s32 first_value, s32 second_value, s32 third_value)
{
    Fun00406ca0Anim *anim;
    Fun00406ca0Frame *frame;
    u32 *anim_offsets;
    s32 now;

    if (state->data == 0) {
        return;
    }
    if (state->anim != state->next_anim) {
        state->offset = 0;
        state->last_time = 0;
        state->frame = 0;
        state->anim = state->next_anim;
    }
    anim_offsets = (u32 *)((u8 *)state->data + state->data->anim_table_offset);
    anim = (Fun00406ca0Anim *)((u8 *)state->data + anim_offsets[state->anim]);
    if (anim == 0) {
        return;
    }
    frame = &anim->frames[state->frame];
    if (frame == 0) {
        return;
    }
    now = FUN_00416b50();
    state->unknown_18 = 0;
    if (frame->duration - ((now - state->last_time) >> 1) + state->last_time < now) {
        state->frame++;
        if (anim->frame_count <= state->frame) {
            state->frame = 0;
        }
        frame = &anim->frames[state->frame];
        if (anim->flags & 2) {
            state->offset = frame->offset;
        } else {
            state->offset += frame->offset;
        }
        target->result = FUN_00407140(target, state->data, frame->image, first_value,
                                      second_value, third_value, state->offset);
        state->last_time = now;
    } else {
        target->result = FUN_00407140(target, state->data, frame->image, first_value,
                                      second_value, third_value, state->offset);
    }
}
