#include "hexplore_types.h"

typedef struct Fun00417ad0Object {
    u32 flags;
    u8 unknown_04[0x08];
    u32 mask_0c;
    u8 unknown_10[0x14];
    s32 field_24;
    u8 unknown_28[0x14];
    u8 field_3c[0x16];
    s16 field_52;
    s16 field_54;
    u8 unknown_56[0x1e];
    s16 field_74;
} Fun00417ad0Object;

typedef struct Fun00417ad0Request {
    u8 unknown_00[0x08];
    s32 type_index;
    u8 unknown_0c[0x04];
    s32 field_10;
    u8 unknown_14[0x04];
    s32 field_18;
    s32 field_1c;
} Fun00417ad0Request;

typedef struct Fun00417ad0TypeInfo {
    u32 mask;
    u8 unknown_04[0x5c];
} Fun00417ad0TypeInfo;

extern Fun00417ad0TypeInfo DAT_004401b8[];
extern s32 DAT_004e5f58;
extern void FUN_0040a680(s32 context, s32 value, s32 kind, void *data,
                         s32 first, s32 second, s32 flags);

// @hexplore 0x00417ad0
// src: EXE 0x00417ad0
void FUN_00417ad0(s32 context, Fun00417ad0Object *object, Fun00417ad0Request *request)
{
    if ((object->flags & 1) == 0 && object->field_52 > 0) {
        if ((object->mask_0c & DAT_004401b8[request->type_index].mask) & 0xff) {
            if (request->field_10 >= object->field_52) {
                s32 total = object->field_54 + object->field_24;
                if (object->field_74 <= total) {
                    object->field_24 = total;
                }
            }
        } else {
            FUN_0040a680(context, DAT_004e5f58, 7, object->field_3c,
                         request->field_18, request->field_1c, 0);
        }
    }
}
