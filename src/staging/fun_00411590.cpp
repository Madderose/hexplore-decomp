#include "hexplore_types.h"

typedef struct Fun00411590Context {
    u8 reserved_00[0x08];
    s32 result;
} Fun00411590Context;

typedef struct Fun00411590State {
    s32 base_w;
    s32 offset_w;
    s32 last_time;
    s16 base_x;
    s16 base_y;
    s16 base_z;
    s16 offset_x;
    s16 offset_y;
    s16 offset_z;
    u8 reserved_18[0x02];
    u8 anim_index;
    u8 frame_index;
} Fun00411590State;

typedef struct Fun00411590Header {
    u8 reserved_00[0x08];
    s32 anim_count;
    u8 reserved_0c[0x0c];
    s32 anim_offsets;
} Fun00411590Header;

typedef struct Fun00411590File {
    u8 reserved_00[0x08];
    Fun00411590Header header;
} Fun00411590File;

typedef struct Fun00411590Frame {
    s32 image;
    s32 x;
    s32 y;
    s32 z;
    s32 w;
    s32 duration;
    u8 reserved_18[0x04];
} Fun00411590Frame;

typedef struct Fun00411590Anim {
    u32 flags;
    s32 frame_count;
    u8 reserved_08[0x04];
    Fun00411590Frame frames[1];
} Fun00411590Anim;

extern "C" {
extern void FUN_004169f0(s32 error_code);
extern s32 FUN_00416d50(void);
extern s32 FUN_00407140(Fun00411590Context* context, Fun00411590File* file, s32 index,
                        s32 x, s32 y, s32 z, s32 w);

// @hexplore 0x00411590
// src: EXE 0x00411590
s32 FUN_00411590(Fun00411590Context* context, Fun00411590State* state, Fun00411590File* file)
{
    Fun00411590Header* header;
    Fun00411590Anim* anim;
    Fun00411590Frame* frame;
    s32 now;

    if (state == 0) {
        return context->result;
    }
    if (file == 0) {
        return context->result;
    }

    header = &file->header;
    if (state->anim_index >= header->anim_count) {
        FUN_004169f0(5);
    }
    anim = (Fun00411590Anim*)((u8*)file
        + ((s32*)((u8*)file + header->anim_offsets))[state->anim_index]);
    if (anim == 0) {
        return context->result;
    }
    frame = &anim->frames[state->frame_index];
    if (frame == 0) {
        return context->result;
    }

    now = FUN_00416d50();
    if (frame->duration + state->last_time < now) {
        state->frame_index++;
        if (state->frame_index >= anim->frame_count) {
            state->frame_index = 0;
            state->offset_w = 0;
            state->offset_x = 0;
            state->offset_y = 0;
            state->offset_z = 0;
        }
        frame = &anim->frames[state->frame_index];
        if (anim->flags & 2) {
            state->offset_x = (s16)frame->x;
            state->offset_y = (s16)frame->y;
            state->offset_z = (s16)frame->z;
            state->offset_w = frame->w;
        } else {
            state->offset_x += (s16)frame->x;
            state->offset_y += (s16)frame->y;
            state->offset_z += (s16)frame->z;
            state->offset_w = frame->w;
        }
        context->result = FUN_00407140(context, file, frame->image,
            state->base_x + state->offset_x, state->base_y + state->offset_y,
            state->base_z + state->offset_z, state->base_w + state->offset_w);
        state->last_time = now;
    } else {
        context->result = FUN_00407140(context, file, frame->image,
            state->base_x + state->offset_x, state->base_y + state->offset_y,
            state->base_z + state->offset_z, state->base_w + state->offset_w);
    }
    return context->result;
}
}
