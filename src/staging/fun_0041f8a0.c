/* MSVC 4.1 register choice depends on the declarations seen first; the byte
   match needs the standard header below. */
#include <string.h>
#include "hexplore_types.h"

struct Fun0041f8a0Object {
    u8 field_00[0x18];
    u8 *data;
};

struct Fun0041f8a0Node {
    s32 field_00;
    void *item;
    s16 x;
    s16 y;
    s16 child_count;
    s16 field_0e;
    s32 children_offset;
};

struct Fun0041f8a0Child {
    s32 node_offset;
    s16 x;
    s16 y;
};

extern void FUN_0041e4d0(struct Fun0041f8a0Object *object, void *item,
                         s32 target, s32 x, s32 y);

// @hexplore 0x0041f8a0
// src: EXE 0x0041f8a0
void FUN_0041f8a0(struct Fun0041f8a0Object *object, s32 node_offset,
                  s32 target, s32 x, s32 y)
{
    struct Fun0041f8a0Node *node;
    struct Fun0041f8a0Child *children;
    s16 i;

    if (object != 0 && object->data != 0) {
        node = (struct Fun0041f8a0Node *)(object->data + node_offset);
        if (node->item != 0) {
            FUN_0041e4d0(object, node->item, target, node->x + x, node->y + y);
        } else {
            children = (struct Fun0041f8a0Child *)(object->data + node->children_offset);
            for (i = 0; i < node->child_count; i++) {
                FUN_0041f8a0(object, children[i].node_offset, target,
                             children[i].x + x, children[i].y + y);
            }
        }
    }
}
