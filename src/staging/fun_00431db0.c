#include <stdio.h>

#include "hexplore_types.h"

extern s32 DAT_0058c570;
extern FILE** DAT_0058b56c;
extern s32 FUN_00431ce0(FILE* stream);

// @hexplore 0x00431db0
// src: EXE 0x00431db0
s32 FUN_00431db0(s32 flag)
{
    s32 i;
    s32 count = 0;
    s32 error_code = 0;

    for (i = 0; i < DAT_0058c570; i++) {
        if (DAT_0058b56c[i] != 0 && (DAT_0058b56c[i]->_flag & (_IOREAD | _IOWRT | _IORW))) {
            if (flag == 1) {
                if (FUN_00431ce0(DAT_0058b56c[i]) != EOF) {
                    count++;
                }
            } else if (flag == 0) {
                if (DAT_0058b56c[i]->_flag & _IOWRT) {
                    if (FUN_00431ce0(DAT_0058b56c[i]) == EOF) {
                        error_code = EOF;
                    }
                }
            }
        }
    }
    return flag == 1 ? count : error_code;
}
