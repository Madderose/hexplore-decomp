#include "hexplore_types.h"

struct Fun00411050Frame {
    s32 image;
    s32 offset_x;
    s32 offset_y;
    s32 offset_z;
    s32 offset_w;
    s32 duration;
    s32 field_18;
};

struct Fun00411050Sequence {
    u32 flags;
    s32 frame_count;
    s32 field_08;
    struct Fun00411050Frame frames[1];
};

struct Fun00411050Header {
    s32 field_00;
    s32 field_04;
    s32 sequence_count;
    s32 field_0c;
    s32 field_10;
    s32 field_14;
    u32 table_offset;
};

struct Fun00411050Entry {
    s32 id;
    s32 timestamp;
    s32* follow_x;
    s32* follow_y;
    s32 handle;
    s16 field_14;
    s16 field_16;
    s16 field_18;
    s16 field_1a;
    s16 field_1c;
    s16 field_1e;
    s16 field_20;
    s16 field_22;
    u8 state;
    u8 sequence;
    u8 frame;
    u8 field_27;
};

struct Fun00411050Target {
    s32 field_00;
    s32 field_04;
    s32 result;
};

extern u8* DAT_0044b118;
extern void FUN_004169f0(s32 code);
extern s32 FUN_00416d50(void);
extern void FUN_00422970(s32 handle);
extern s32 FUN_00407140(struct Fun00411050Target* target, u8* data, s32 image,
                        s32 x, s32 y, s32 z, s32 w);

static __inline struct Fun00411050Sequence* get_sequence(const struct Fun00411050Entry* entry)
{
    struct Fun00411050Header* header = (struct Fun00411050Header*)(DAT_0044b118 + 8);

    if (entry->sequence >= header->sequence_count) {
        FUN_004169f0(0xc);
    }
    return (struct Fun00411050Sequence*)(DAT_0044b118 +
        ((u32*)(DAT_0044b118 + header->table_offset))[entry->sequence]);
}

// @hexplore 0x00411050
// src: EXE 0x00411050
s32 FUN_00411050(struct Fun00411050Target* target, struct Fun00411050Entry* entry, s32 draw)
{
    struct Fun00411050Sequence* seq;
    struct Fun00411050Frame* frame;
    s32 now;

    if (!entry) {
        return target->result;
    }
    if (!DAT_0044b118) {
        return target->result;
    }
    seq = get_sequence(entry);
    if (!seq) {
        return target->result;
    }
    frame = &seq->frames[entry->frame];
    if (!frame) {
        return target->result;
    }
    if (entry->follow_x) {
        entry->field_14 = (s16)*entry->follow_x;
    }
    if (entry->follow_y) {
        entry->field_16 = (s16)*entry->follow_y;
    }
    now = FUN_00416d50();
    if (frame->duration + entry->timestamp < now) {
        entry->frame++;
        if (seq->frame_count <= entry->frame) {
            if (!(seq->flags & 4)) {
                entry->state = 0;
                if (entry->handle != -1) {
                    FUN_00422970(entry->handle);
                }
                return target->result;
            }
            entry->frame = 0;
            entry->field_1c = 0;
            entry->field_1e = 0;
            entry->field_20 = 0;
        }
        frame = &seq->frames[entry->frame];
        if (seq->flags & 2) {
            entry->field_1c = (s16)frame->offset_x;
            entry->field_1e = (s16)frame->offset_y;
            entry->field_20 = (s16)frame->offset_z;
            entry->field_1a = (s16)frame->offset_w;
        } else {
            entry->field_1c += (s16)frame->offset_x;
            entry->field_1e += (s16)frame->offset_y;
            entry->field_20 += (s16)frame->offset_z;
            entry->field_1a += (s16)frame->offset_w;
        }
        if (draw == 1) {
            target->result = FUN_00407140(target, DAT_0044b118, frame->image,
                                          entry->field_14 + entry->field_1c,
                                          entry->field_16 + entry->field_1e,
                                          entry->field_18 + entry->field_20,
                                          entry->field_1a);
        }
        entry->timestamp = now;
        return target->result;
    }
    if (draw == 1) {
        target->result = FUN_00407140(target, DAT_0044b118, frame->image,
                                      entry->field_14 + entry->field_1c,
                                      entry->field_16 + entry->field_1e,
                                      entry->field_18 + entry->field_20,
                                      entry->field_1a);
    }
    return target->result;
}
