#include "hexplore_types.h"

extern "C" {

struct Fun00425900Dst {
    u8 reserved_00[0x08];
    s32 result;
};

struct Fun00425900State {
    s32 last_time;
    u8 reserved_04[0x08];
    u16 type_index;
    u8 reserved_0e[0x04];
    u8 frame_index;
    u8 alpha;
};

struct Fun00425900BankSub {
    u8 reserved_00[0x08];
    s32 max_id;
    u8 reserved_0c[0x0c];
    s32 offsets_pos;
};

struct Fun00425900Bank {
    u8 reserved_00[0x08];
    struct Fun00425900BankSub sub;
};

struct Fun00425900Type {
    s32 id;
    u8 reserved_04[0x38];
};

struct Fun00425900Frame {
    s32 sprite_id;
    s32 off_x;
    s32 off_y;
    s32 off_z;
    s32 flags;
    s32 duration;
    s32 reserved_18;
};

struct Fun00425900Anim {
    u32 reserved_00;
    s32 frame_count;
    u32 reserved_08;
    struct Fun00425900Frame frames[1];
};

struct Fun00425900Lut {
    u8 table[256];
};

extern struct Fun00425900Bank* DAT_004d70e4;
extern struct Fun00425900Type DAT_004d70f0[];
extern struct Fun00425900Lut DAT_00485170[];
extern s32 DAT_004dbbec;

extern void FUN_004169f0(s32 code);
extern s32 FUN_00416d50(void);
extern s32 FUN_00407140(struct Fun00425900Dst* dst, struct Fun00425900Bank* bank,
                        s32 sprite_id, s32 x, s32 y, s32 z, s32 flags);
extern s32 FUN_004071d0(struct Fun00425900Dst* dst, struct Fun00425900Bank* bank,
                        s32 sprite_id, s32 x, s32 y, s32 z, s32 flags, u8* lut);

// @hexplore 0x00425900
// src: EXE 0x00425900
void FUN_00425900(struct Fun00425900Dst* dst, struct Fun00425900State* state,
                  s32 x, s32 y, s32 z)
{
    struct Fun00425900BankSub* sub;
    s32 id;
    u8* base;
    s32* offsets;
    s32 now;
    struct Fun00425900Anim* anim;
    struct Fun00425900Frame* frame;
    s32 lut_index;

    id = DAT_004d70f0[state->type_index].id;
    sub = &DAT_004d70e4->sub;
    if (sub->max_id <= id) {
        FUN_004169f0(4);
    }
    base = (u8*)DAT_004d70e4;
    offsets = (s32*)(base + sub->offsets_pos);
    anim = (struct Fun00425900Anim*)(base + offsets[id]);
    if (anim == 0) {
        return;
    }
    frame = &anim->frames[state->frame_index];
    if (frame == 0) {
        return;
    }
    now = FUN_00416d50();
    if (frame->duration + state->last_time < now) {
        state->frame_index++;
        if (state->frame_index >= anim->frame_count) {
            state->frame_index = 0;
        }
        frame = &anim->frames[state->frame_index];
        state->last_time = now;
    }
    if (state->alpha == 0) {
        dst->result = FUN_00407140(dst, DAT_004d70e4, frame->sprite_id,
                                   x + frame->off_x, y + frame->off_y,
                                   z + frame->off_z, frame->flags);
    } else {
        lut_index = state->alpha;
        if (lut_index > 8) {
            lut_index = 16 - lut_index;
        } else {
            lut_index--;
        }
        dst->result = FUN_004071d0(dst, DAT_004d70e4, frame->sprite_id,
                                   x + frame->off_x, y + frame->off_y,
                                   z + frame->off_z, frame->flags,
                                   DAT_00485170[lut_index].table);
        if (DAT_004dbbec) {
            state->alpha--;
        }
    }
}

}
