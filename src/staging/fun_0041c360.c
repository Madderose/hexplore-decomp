#include "hexplore_types.h"

struct Fun0041c360Track {
    u8 reserved_00[0x100];
    s32 speeds[22];
    s32 frame_limits[10];
    s32 starts[15];
    s32 position;
    s32 segment;
    s32 last_segment;
    s32 frame;
    s32 speed;
};

// @hexplore 0x0041c360
// src: EXE 0x0041c360
void FUN_0041c360(struct Fun0041c360Track* track)
{
    if (track->position < 0) {
        track->position = 0;
    }
    if (track->segment > 1) {
        if (track->position < track->starts[track->segment]) {
            track->position = track->starts[track->segment];
        }
    }
    if (track->starts[track->segment + 1] <= track->position) {
        track->segment = track->last_segment;
    }
    if (track->segment == track->last_segment) {
        track->position = track->starts[track->last_segment];
    }
    if (track->frame < 0) {
        track->frame = 0;
    }
    if (track->frame > track->frame_limits[track->segment]) {
        track->frame = track->frame_limits[track->segment];
    }
    track->speed = track->speeds[track->segment];
}
