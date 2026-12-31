#include "hexplore_types.h"

struct Fun0041f860Item {
    u32 field_00;
    u32 field_04;
    u32 field_08;
};

struct Fun0041f860Child {
    u8 field_00[0x18];
    struct Fun0041f860Item* items;
};

struct Fun0041f860Object {
    u8 field_00[0x18];
    struct Fun0041f860Child* child;
};

extern void FUN_0041e4d0(
    struct Fun0041f860Object* obj,
    struct Fun0041f860Item* item,
    s32 arg2,
    s32 arg3,
    s32 arg4
);

// @hexplore 0x0041f860
// src: EXE 0x0041f860
void FUN_0041f860(
    struct Fun0041f860Object* obj,
    s32 item_index,
    s32 arg2,
    s32 arg3,
    s32 arg4
)
{
    if (obj != 0 && obj->child != 0) {
        FUN_0041e4d0(obj, &obj->child->items[item_index], arg2, arg3, arg4);
    }
}
