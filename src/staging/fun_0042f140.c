#include <stdlib.h>
#include <string.h>
#include "hexplore_types.h"

extern void* FUN_0042bae0(u32 size);
extern void FUN_0042bf70(s32 code);
extern void FUN_0042bb60(void* block);

extern char* DAT_004e61a0;
extern char** DAT_004e6174;

// @hexplore 0x0042f140
// src: CRT_LIB stdenvp.obj::__setenvp
void crt_setenvp(void)
{
    char* p;
    char** env;
    s32 numstrings;
    s32 cchars;

    numstrings = 0;
    p = DAT_004e61a0;

    while (*p != '\0') {
        if (*p != '=') {
            ++numstrings;
        }
        p += strlen(p) + 1;
    }

    if ((DAT_004e6174 = env = (char**)FUN_0042bae0((numstrings + 1) * sizeof(char*))) == NULL) {
        FUN_0042bf70(9);
    }

    for (p = DAT_004e61a0; *p != '\0'; p += cchars) {
        cchars = strlen(p) + 1;
        if (*p != '=') {
            if ((*env = (char*)FUN_0042bae0(cchars)) == NULL) {
                FUN_0042bf70(9);
            }
            strcpy(*env, p);
            env++;
        }
    }
    FUN_0042bb60(DAT_004e61a0);
    *env = NULL;
}
