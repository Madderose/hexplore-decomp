#include <string.h>
#include "hexplore_types.h"

// @hexplore 0x00421730
// src: EXE 0x00421730
s32 FUN_00421730(const u8* src, u8* dst)
{
    u32 count = *(const u32*)src;
    s32 total = 0;

    src += 4;
    while (count != 0) {
        s32 cmd = (s8)*src++;
        if (cmd & 0x80) {
            s32 run_len = cmd & 0x7f;
            if (run_len > 0) {
                memset(dst, 0, (size_t)run_len);
                total += run_len;
                dst += run_len;
            }
        } else if (cmd > 0) {
            s32 copy_len = cmd;
            total += copy_len;
            do {
                *dst++ = *src++;
                copy_len--;
            } while (copy_len != 0);
        }
        count--;
    }
    return 1;
}
