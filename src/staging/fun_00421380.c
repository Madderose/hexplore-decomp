#include <string.h>
#include "hexplore_types.h"

typedef struct Fun00421380Frame {
    u8 reserved_00[4];
    s32 image_offset;
    s16 origin_x;
    s16 origin_y;
    u8 reserved_0c[8];
} Fun00421380Frame;

typedef struct Fun00421380Image {
    u16 reserved_00;
    u16 width;
    u16 height;
} Fun00421380Image;

typedef struct Fun00421380Header {
    u8 reserved_00[0x1c];
    s32 frame_table_offset;
} Fun00421380Header;

typedef struct Fun00421380Object {
    u8 reserved_00[0x10];
    s32 pitch;
    u8 reserved_14[4];
    u8* data;
} Fun00421380Object;

typedef struct Fun00421380SurfaceDesc {
    u32 size;
    u32 flags;
    u32 height;
    u32 width;
    s32 pitch;
    u8 reserved_014[0x10];
    void* surface;
    u8 reserved_028[0x44];
} Fun00421380SurfaceDesc;

typedef struct Fun00421380Surface Fun00421380Surface;
typedef struct Fun00421380SurfaceVtbl {
    void* reserved_000[25];
    s32 (__stdcall *lock)(Fun00421380Surface* self, void* rect, Fun00421380SurfaceDesc* desc,
                          u32 flags, void* event);
    void* reserved_068[6];
    s32 (__stdcall *unlock)(Fun00421380Surface* self, void* surface);
} Fun00421380SurfaceVtbl;
struct Fun00421380Surface {
    Fun00421380SurfaceVtbl* vtbl;
};

extern Fun00421380Surface* DAT_004d5ddc;
extern s32 DAT_004ea3d8;
extern s32 DAT_004ea3f0;
extern s32 DAT_004ea3f4;
extern s32 DAT_004ea3f8;

extern void FUN_0041f860(Fun00421380Object* obj, s32 frame_index, void* surface, s32 arg3,
                         s32 arg4);

// @hexplore 0x00421380
// src: EXE 0x00421380
s32 FUN_00421380(Fun00421380Object* obj, s32 frame_index)
{
    Fun00421380SurfaceDesc desc;
    Fun00421380Frame* frame;

    frame = (Fun00421380Frame*)(obj->data +
                                ((Fun00421380Header*)obj->data)->frame_table_offset) +
            frame_index;
    DAT_004ea3f8 = frame->origin_x;
    DAT_004ea3f4 = frame->origin_y;
    DAT_004ea3d8 = ((Fun00421380Image*)(obj->data + frame->image_offset))->width;
    DAT_004ea3f0 = ((Fun00421380Image*)(obj->data + frame->image_offset))->height;

    if (DAT_004ea3d8 > 32 || DAT_004ea3f0 > 32) {
        return 0;
    }

    desc.size = sizeof(desc);
    if (DAT_004d5ddc->vtbl->lock(DAT_004d5ddc, 0, &desc, 0, 0) == 0) {
        obj->pitch = desc.pitch;
        memset(desc.surface, 0, desc.pitch * 32);
        FUN_0041f860(obj, frame_index, desc.surface, 0, 0);
        DAT_004d5ddc->vtbl->unlock(DAT_004d5ddc, desc.surface);
        return 1;
    }
    return 0;
}
