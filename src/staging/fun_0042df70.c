#include "hexplore_types.h"

extern void FUN_0042df20(s32 arg0, s32 arg1, s32 *result);

// @hexplore 0x0042df70
// src: CRT_LIB output.obj::_write_multi_char
void crt_write_multi_char(s32 arg0, s32 count, s32 arg2, s32 *result)
{
    while (count-- > 0) {
        FUN_0042df20(arg0, arg2, result);
        if (*result == -1) {
            break;
        }
    }
}
