#include "hexplore_types.h"

typedef struct Fun004157d0Block {
    void *data;
    s32 size;
    u16 flags;
    u16 type;
} Fun004157d0Block;

extern Fun004157d0Block *DAT_0044cdac;
extern s32 DAT_0044cdb0;
extern s32 DAT_0044cdb4;
extern s32 DAT_0044cdc0;
extern s32 DAT_0044cdc8;
extern s32 DAT_0044cdbc;

extern void FUN_004169f0(s32 code);
extern void *FUN_00415990(s32 size, u16 flags);
extern void *FUN_0042bae0(s32 size);

// @hexplore 0x004157d0
// src: EXE 0x004157d0
void *FUN_004157d0(s32 size, u16 flags)
{
    Fun004157d0Block *block;
    s32 i;

    if (DAT_0044cdac == 0) {
        return 0;
    }
    if (size == 0) {
        return 0;
    }
    block = DAT_0044cdac;
    for (i = 0; i < 2000 && block->type != 0; i++) {
        block++;
    }
    if (block->type == 0) {
        switch (flags & 0xf000) {
        case 0x2000:
        case 0x4000:
            return 0;
        case 0x8000:
            if (DAT_0044cdb4 + size > DAT_0044cdb0) {
                FUN_004169f0(3);
                return FUN_00415990(size, flags);
            }
            block->data = FUN_0042bae0(size);
            if (block->data == 0) {
                FUN_004169f0(0xe);
                return FUN_00415990(size, flags);
            }
            block->size = size;
            block->flags = flags;
            block->type = 1;
            DAT_0044cdb4 += size;
            DAT_0044cdbc++;
            if (DAT_0044cdb4 > DAT_0044cdc0) {
                DAT_0044cdc0 = DAT_0044cdb4;
            }
            if (DAT_0044cdbc > DAT_0044cdc8) {
                DAT_0044cdc8 = DAT_0044cdbc;
            }
            break;
        }
        return block->data;
    }
    FUN_004169f0(0x11);
    return FUN_00415990(size, flags);
}
