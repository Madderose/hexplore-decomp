/* <windows.h> is not referenced, but it changes the code MSVC 4.1 generates here. */
#include <windows.h>
#include "hexplore_types.h"

typedef struct Fun00411860Header {
    u8 unk_00[0x08];
    s32 anim_count;
    u8 unk_0c[0x0c];
    s32 anim_offsets;
} Fun00411860Header;

typedef struct Fun00411860Bank {
    u8 unk_00[0x08];
    Fun00411860Header header;
} Fun00411860Bank;

typedef struct Fun00411860Frame {
    s32 image;
    s32 x;
    s32 y;
    s32 z;
    s32 w;
    s32 duration;
    u8 unk_18[0x04];
} Fun00411860Frame;

typedef struct Fun00411860Anim {
    u32 flags;
    s32 frame_count;
    u8 unk_08[0x04];
    Fun00411860Frame frames[1];
} Fun00411860Anim;

typedef struct Fun00411860Kind {
    s32 anim;
    s32 x;
    s32 y;
    s32 z;
} Fun00411860Kind;

typedef struct Fun00411860Context {
    u8 unk_00[0x08];
    s32 result;
} Fun00411860Context;

typedef struct Fun00411860View {
    u8 unk_00[0x14];
    s32 base_z;
    u8 unk_18[0x40];
    Fun00411860Bank *bank;
    Fun00411860Kind *kinds;
    s32 kind_count;
    u8 unk_64[0x6c];
    Fun00411860Context context;
} Fun00411860View;

typedef struct Fun00411860Actor {
    u32 flags;
    u8 unk_04[0x04];
    s32 kind;
    u8 unk_0c[0x24];
    s32 tile_x;
    s32 tile_y;
    s32 next_x;
    s32 next_y;
    u8 unk_40[0x04];
    s32 frame;
    s32 offset_x;
    s32 offset_y;
    s32 offset_z;
    s32 offset_w;
    s32 last_time;
    s32 move_time;
} Fun00411860Actor;

extern void FUN_004169f0(s32 code);
extern s32 FUN_00416d50(void);
extern s32 FUN_00407140(Fun00411860Context *context, Fun00411860Bank *bank, s32 image,
                        s32 x, s32 y, s32 z, s32 w);

static __inline Fun00411860Anim *fun_00411860_anim(Fun00411860Bank *bank, Fun00411860Header *header, s32 index)
{
    if (header->anim_count <= index) {
        FUN_004169f0(0xb);
    }
    return (Fun00411860Anim *)((u8 *)bank
        + ((s32 *)((u8 *)bank + header->anim_offsets))[index]);
}

// @hexplore 0x00411860
// src: EXE 0x00411860
/* Advances an actor's animation and walking offset, then draws the current frame. */
void FUN_00411860(Fun00411860View *view, Fun00411860Actor *actor)
{
    Fun00411860Bank *bank;
    Fun00411860Header *header;
    Fun00411860Kind *kind;
    Fun00411860Anim *anim;
    Fun00411860Frame *frame;
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    s32 now;
    s32 step_x;
    s32 step_y;
    s32 remaining;

    if (actor == 0) {
        return;
    }
    bank = view->bank;
    if (bank == 0) {
        return;
    }
    header = &bank->header;
    if (view->kind_count <= actor->kind) {
        FUN_004169f0(0xb);
    }
    kind = &view->kinds[actor->kind];
    if (kind == 0) {
        return;
    }
    pos_x = actor->tile_x * 16 + kind->x;
    pos_y = actor->tile_y * 16 + kind->y;
    pos_z = view->base_z + kind->z;
    anim = fun_00411860_anim(bank, header, kind->anim);
    if (anim == 0) {
        return;
    }
    frame = &anim->frames[actor->frame];
    if (frame == 0) {
        return;
    }
    now = FUN_00416d50();
    step_x = 0;
    step_y = 0;
    if (actor->flags & 2) {
        if (actor->move_time + 1000 > now) {
            remaining = actor->move_time - now + 1000;
            step_x = (actor->next_x - actor->tile_x) * remaining * 16 / 1000;
            step_y = (actor->next_y - actor->tile_y) * remaining * 16 / 1000;
        } else {
            actor->flags &= ~2;
        }
    }
    if (frame->duration + actor->last_time < now) {
        actor->frame++;
        if (anim->frame_count <= actor->frame) {
            actor->frame = 0;
            actor->offset_x = 0;
            actor->offset_y = 0;
            actor->offset_z = 0;
            anim = fun_00411860_anim(bank, header, kind->anim);
            if (anim == 0) {
                return;
            }
        }
        frame = &anim->frames[actor->frame];
        if (frame == 0) {
            return;
        }
        if (!(anim->flags & 2)) {
            actor->offset_x += frame->x;
            actor->offset_y += frame->y;
            actor->offset_z += frame->z;
        } else {
            actor->offset_x = frame->x;
            actor->offset_y = frame->y;
            actor->offset_z = frame->z;
        }
        actor->offset_w = frame->w;
        view->context.result = FUN_00407140(&view->context, bank, frame->image,
            actor->offset_x + step_x + pos_x, actor->offset_y + step_y + pos_y,
            actor->offset_z + pos_z, actor->offset_w);
        actor->last_time = now;
    } else {
        view->context.result = FUN_00407140(&view->context, bank, frame->image,
            actor->offset_x + step_x + pos_x, actor->offset_y + step_y + pos_y,
            actor->offset_z + pos_z, actor->offset_w);
    }
}
