#include "hexplore_types.h"

typedef struct Fun00421050SurfaceDesc {
    u32 size;
    u32 flags;
    u32 height;
    u32 width;
    u8 reserved_010[0x58];
    u32 caps;
} Fun00421050SurfaceDesc;

typedef struct Fun00421050ColorKey {
    u32 low;
    u32 high;
} Fun00421050ColorKey;

typedef struct Fun00421050Surface Fun00421050Surface;
typedef struct Fun00421050SurfaceVtbl {
    void* reserved_000[2];
    u32 (__stdcall *release)(Fun00421050Surface* self);
    void* reserved_00c[26];
    s32 (__stdcall *set_color_key)(Fun00421050Surface* self, u32 flags,
                                   Fun00421050ColorKey* key);
} Fun00421050SurfaceVtbl;
struct Fun00421050Surface {
    Fun00421050SurfaceVtbl* vtbl;
};

typedef struct Fun00421050Device Fun00421050Device;
typedef struct Fun00421050DeviceVtbl {
    void* reserved_000[6];
    s32 (__stdcall *create_surface)(Fun00421050Device* self, Fun00421050SurfaceDesc* desc,
                                    Fun00421050Surface** surface, void* outer);
} Fun00421050DeviceVtbl;
struct Fun00421050Device {
    Fun00421050DeviceVtbl* vtbl;
};

extern Fun00421050Device* DAT_0044e0f4;
extern Fun00421050Surface* DAT_004d5dd8;
extern Fun00421050Surface* DAT_004d5ddc;
extern s32 DAT_004ea3e0;
extern s32 DAT_004ea3e8;

// @hexplore 0x00421050
// src: EXE 0x00421050
s32 FUN_00421050(void)
{
    Fun00421050SurfaceDesc desc;
    Fun00421050ColorKey key;

    desc.size = sizeof(desc);
    desc.flags = 7;
    desc.caps = 0x840;
    desc.width = 0x20;
    desc.height = 0x20;
    if (DAT_0044e0f4->vtbl->create_surface(DAT_0044e0f4, &desc, &DAT_004d5dd8, 0) == 0) {
        desc.width = 0x20;
        desc.height = 0x20;
        desc.size = sizeof(desc);
        desc.flags = 7;
        if (DAT_0044e0f4->vtbl->create_surface(DAT_0044e0f4, &desc, &DAT_004d5ddc, 0) == 0) {
            key.low = 0;
            key.high = 0;
            DAT_004d5ddc->vtbl->set_color_key(DAT_004d5ddc, 8, &key);
            DAT_004ea3e0 = -1;
            DAT_004ea3e8 = -1;
            return 1;
        }
        DAT_004d5dd8->vtbl->release(DAT_004d5dd8);
        return 0;
    }
    return 0;
}
