#include <string.h>

#include "hexplore_types.h"

extern s32 DAT_004e6ba0;

extern void *FUN_0042bae0(u32 size);
extern void FUN_0042bb60(void *mem);
extern s32 FUN_00430ca0(s32 locale, u32 flags, const u8 *source, s32 source_size,
                        u8 *dest, s32 dest_size, s32 code_page);

/* Behaves like the C runtime in-place string upper-casing routine. */
// @hexplore 0x004322a0
// src: CRT_LIB strupr.obj::__strupr
char *crt_strupr(char *string)
{
    s32 size;
    char *buffer = 0;
    char *cursor;

    if (DAT_004e6ba0 == 0) {
        for (cursor = string; *cursor; ++cursor) {
            if (*cursor >= 'a' && *cursor <= 'z') {
                *cursor -= 'a' - 'A';
            }
        }
        return string;
    }
    size = FUN_00430ca0(DAT_004e6ba0, 0x200, (const u8 *)string, -1, 0, 0, 0);
    if (size != 0) {
        buffer = (char *)FUN_0042bae0(size);
        if (buffer != 0) {
            if (FUN_00430ca0(DAT_004e6ba0, 0x200, (const u8 *)string, -1,
                             (u8 *)buffer, size, 0) != 0) {
                strcpy(string, buffer);
            }
        }
    }
    FUN_0042bb60(buffer);
    return string;
}
