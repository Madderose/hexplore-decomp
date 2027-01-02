#include <windows.h>
#include <stdlib.h>
#include "hexplore_types.h"

extern void FUN_0042f2c0(char* cmdstart, char** argv, char* args, s32* numargs, s32* numchars);
extern void* FUN_0042bae0(u32 size);
extern void FUN_0042bf70(s32 code);

extern char DAT_004eb608[MAX_PATH];
extern char* DAT_0058c684;
extern char* DAT_004e6184;
extern char** DAT_004e616c;
extern s32 DAT_004e6168;

// @hexplore 0x0042f220
// src: CRT_LIB stdargv.obj::__setargv
// @sym __imp__GetModuleFileNameA@12 0x005952a0
void crt_setargv(void)
{
    char* p;
    char* cmdstart;
    s32 numargs;
    s32 numchars;

    GetModuleFileNameA(NULL, DAT_004eb608, MAX_PATH);
    DAT_004e6184 = DAT_004eb608;
    cmdstart = (*DAT_0058c684 == '\0') ? DAT_004eb608 : DAT_0058c684;

    FUN_0042f2c0(cmdstart, NULL, NULL, &numargs, &numchars);

    p = (char*)FUN_0042bae0(numargs * sizeof(char*) + numchars * sizeof(char));
    if (p == NULL) {
        FUN_0042bf70(8);
    }

    FUN_0042f2c0(cmdstart, (char**)p, p + numargs * sizeof(char*), &numargs, &numchars);

    DAT_004e6168 = numargs - 1;
    DAT_004e616c = (char**)p;
}
