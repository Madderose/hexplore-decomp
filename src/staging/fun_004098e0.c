#include "hexplore_types.h"

typedef struct Fun004098e0Shake {
    f64 value_x;
    f64 value_y;
    s32 angle;
    u32 flags;
    s32 start_time;
} Fun004098e0Shake;

typedef struct Fun004098e0Object {
    u8 reserved_00[0xb0];
    Fun004098e0Shake shake;
} Fun004098e0Object;

extern s32 FUN_00416d70(void);
extern void FUN_004098d0(Fun004098e0Object *object);
extern s32 FUN_00415d00(s32 limit);

// @hexplore 0x004098e0
// src: EXE 0x004098e0
void FUN_004098e0(Fun004098e0Object *object)
{
    if (object->shake.flags & 3) {
        Fun004098e0Shake *shake = &object->shake;
        s32 now = FUN_00416d70();
        s32 half;
        s32 range;

        if (shake->start_time + 1000 < now) {
            FUN_004098d0(object);
            return;
        }
        range = (shake->start_time - now) * 25 / 1000 + 25;
        half = range >> 1;
        shake->value_x += FUN_00415d00(range) - half;
        shake->value_y += FUN_00415d00(range) - half;
        shake->angle += FUN_00415d00(range) - half;
        shake->angle &= 0x7ff;
    }
}
