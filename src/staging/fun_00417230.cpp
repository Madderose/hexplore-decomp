#include "hexplore_types.h"

extern "C" {

struct Fun00417230Anim {
    s32 packed;
    s32 tile_x;
    s32 tile_y;
    s32 z;
    s32 depth;
};

struct Fun00417230Header {
    u8 reserved_00[0x08];
    s32 sequence_count;
    u8 reserved_0c[0x0c];
    s32 sequence_table;
};

struct Fun00417230Frame {
    s32 image;
    s32 offset_x;
    s32 offset_y;
    s32 offset_z;
    s16 offset_depth;
    s16 reserved_12;
    s32 duration;
    s32 reserved_18;
};

struct Fun00417230Sequence {
    u32 flags;
    s32 frame_count;
    s32 reserved_08;
    struct Fun00417230Frame frames[1];
};

struct Fun00417230Sprite {
    u32 flags;
    u8 reserved_04[0x44];
    s32 depth;
    s32 last_time;
    u8 reserved_50[0x26];
    s16 direction;
    s16 frame;
    s16 offset_x;
    s16 offset_y;
    s16 offset_z;
    u8 anim_index;
    u8 cell_x;
    u8 cell_y;
};

struct Fun00417230Context {
    u8 reserved_00[0x40];
    u8 **resources;
    u8 reserved_44[0x04];
    struct Fun00417230Anim *anims;
    s32 anim_count;
    u8 reserved_50[0x80];
    u8 surface[0x08];
    s32 result;
};

extern void FUN_004169f0(s32 code);
extern s32 FUN_00416d50(void);
extern s32 FUN_00407140(void *surface, u8 *resource, s32 image, s32 x, s32 y, s32 z, s32 depth);

// @hexplore 0x00417230
// src: EXE 0x00417230
void FUN_00417230(struct Fun00417230Context *context, struct Fun00417230Sprite *sprite)
{
    struct Fun00417230Anim *anim;
    struct Fun00417230Header *header;
    struct Fun00417230Sequence *sequence;
    struct Fun00417230Frame *frame;
    u8 *resource;
    s32 x;
    s32 y;
    s32 z;
    s32 now;
    s32 index;
    s32 packed;

    if (!sprite || !context->resources) {
        return;
    }
    if (sprite->anim_index >= context->anim_count) {
        FUN_004169f0(1);
    }
    anim = &context->anims[sprite->anim_index];
    if (!anim) {
        return;
    }
    packed = anim->packed;
    resource = context->resources[packed >> 8];
    header = (struct Fun00417230Header *)(resource + 8);
    x = sprite->cell_x * 16 + anim->tile_x;
    y = sprite->cell_y * 16 + anim->tile_y;
    z = anim->z;
    index = sprite->direction + (packed & 0xff);
    if (index >= header->sequence_count) {
        FUN_004169f0(1);
    }
    sequence = (struct Fun00417230Sequence *)(resource
                                              + ((s32 *)(resource + header->sequence_table))[index]);
    if (!sequence) {
        return;
    }
    frame = &sequence->frames[sprite->frame];
    if (!frame) {
        return;
    }
    now = FUN_00416d50();
    if (sprite->last_time + frame->duration < now) {
        sprite->frame++;
        if (sequence->frame_count <= sprite->frame) {
            sprite->frame = 0;
            sprite->offset_x = 0;
            sprite->offset_y = 0;
            sprite->offset_z = 0;
            if (sprite->direction == 1) {
                sprite->direction = 2;
            }
            if (sprite->direction == 3) {
                sprite->direction = 0;
            }
            if (sprite->flags & 4) {
                sprite->direction = 1;
                if (!(sprite->flags & 1)) {
                    sprite->direction = 3;
                }
                sprite->flags &= ~4;
            }
            index = (anim->packed & 0xff) + sprite->direction;
            if (index >= header->sequence_count) {
                FUN_004169f0(1);
            }
            sequence =
                (struct Fun00417230Sequence *)(resource
                                               + ((s32 *)(resource + header->sequence_table))[index]);
            if (!sequence) {
                return;
            }
        }
        frame = &sequence->frames[sprite->frame];
        if (!frame) {
            return;
        }
        if (!(sequence->flags & 2)) {
            sprite->offset_x += frame->offset_x;
            sprite->offset_y += frame->offset_y;
            sprite->offset_z += frame->offset_z;
            sprite->depth += frame->offset_depth;
        } else {
            sprite->offset_x = frame->offset_x;
            sprite->offset_y = frame->offset_y;
            sprite->offset_z = frame->offset_z;
            sprite->depth = frame->offset_depth;
        }
        s32 depth = anim->depth + sprite->depth;
        context->result = FUN_00407140(context->surface, resource, frame->image,
                                       sprite->offset_x + x, sprite->offset_y + y,
                                       sprite->offset_z + z, depth);
        sprite->last_time = now;
    } else {
        context->result = FUN_00407140(context->surface, resource, frame->image,
                                       sprite->offset_x + x, sprite->offset_y + y,
                                       sprite->offset_z + z, anim->depth + sprite->depth);
    }
}

}
