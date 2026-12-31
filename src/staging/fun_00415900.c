#include <string.h>
#include "hexplore_types.h"

typedef struct Fun00415900Block {
    void* data;
    u32 size;
    u16 flags;
    u16 type;
} Fun00415900Block;

extern Fun00415900Block* DAT_0044cdac;
extern u32 DAT_0044cdb4;
extern u32 DAT_0044cdb8;
extern u32 DAT_0044cdbc;

extern void FUN_0042bb60(void* ptr);

// @hexplore 0x00415900
// src: EXE 0x00415900
void FUN_00415900(void* ptr)
{
    Fun00415900Block* block;
    s32 index;

    if (ptr) {
        block = DAT_0044cdac;
        for (index = 0; index < 2000; index++) {
            if (block->type != 0 && block->data == ptr && (block->flags & 0x8000)) {
                FUN_0042bb60(block->data);
                if (block->type == 1) {
                    DAT_0044cdb4 -= block->size;
                }
                if (block->type == 2) {
                    DAT_0044cdb8 -= block->size;
                }
                DAT_0044cdbc--;
                memset(block, 0, sizeof(*block));
                block->type = 0;
                return;
            }
            block++;
        }
    }
}
