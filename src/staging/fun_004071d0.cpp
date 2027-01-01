#include "hexplore_types.h"

extern "C" {

struct Fun004071d0Target {
    s32 field_00;
    s32 field_04;
    s32 result;
};

struct Fun004071d0Frame {
    s32 field_00;
    s32 field_04;
    s32 x;
    s32 y;
    s32 width;
    s32 height;
};

struct Fun004071d0Section {
    s32 field_00;
    s32 frame_count;
    s32 field_08;
    s32 field_0c;
    s32 field_10;
    s32 frames_offset;
};

struct Fun004071d0Resource {
    s32 field_00;
    s32 field_04;
    struct Fun004071d0Section section;
};

extern s32 FUN_00408250(struct Fun004071d0Target* target, s32 x, s32 y, s32 width,
                        s32 height, struct Fun004071d0Resource* resource, s32 frame_data,
                        s32 flags);

// @hexplore 0x004071d0
// src: EXE 0x004071d0
s32 FUN_004071d0(struct Fun004071d0Target* target, struct Fun004071d0Resource* resource,
                 s32 index, s32 x, s32 y, s32 width, s32 height, s32 flags)
{
    struct Fun004071d0Section* section;
    struct Fun004071d0Frame* frame;
    s32 frame_x;
    s32 frame_y;
    s32 frame_width;
    s32 frame_height;

    if (!resource) {
        return target->result;
    }
    section = &resource->section;
    if (section->frame_count <= index || index < 0) {
        return target->result;
    }
    frame = (struct Fun004071d0Frame*)((u8*)resource + section->frames_offset) + index;
    if (!frame) {
        return target->result;
    }
    frame_x = frame->x + x;
    frame_y = frame->y + y;
    frame_width = frame->width + width;
    frame_height = frame->height + height;
    target->result = FUN_00408250(target, frame_x, frame_y, frame_width, frame_height,
                                  resource, frame->field_04, flags);
    return target->result;
}

}
