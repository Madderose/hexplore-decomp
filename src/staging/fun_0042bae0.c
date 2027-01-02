#include "hexplore_types.h"

extern s32 DAT_004e6580;
extern s32 FUN_0042bb00(u32 first, s32 second);

// @hexplore 0x0042bae0
// src: CRT_LIB malloc.obj::_malloc
s32 crt_malloc(u32 value)
{
    return FUN_0042bb00(value, DAT_004e6580);
}
