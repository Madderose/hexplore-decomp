#include <windows.h>
#include <string.h>
#include "hexplore_types.h"

#define ENV_API_WIDE 1
#define ENV_API_ANSI 2

extern s32 DAT_004e6830;

extern void* FUN_0042bae0(u32 size);
extern void FUN_0042bb60(void* block);

// @sym __imp__GetEnvironmentStringsW@0 0x00595324
// @sym __imp__GetEnvironmentStrings@0 0x00595294
// @sym __imp__WideCharToMultiByte@32 0x00595320
// @sym __imp__FreeEnvironmentStringsW@4 0x00595284
// @sym __imp__FreeEnvironmentStringsA@4 0x00595290

/* C runtime helper: returns the process environment block as ANSI strings. */
// @hexplore 0x0042f4a0
// src: CRT_LIB aw_env.obj::___crtGetEnvironmentStringsA
void* crt_get_environment_strings_a(void)
{
    WCHAR* wide_env;
    char* ansi_env;
    WCHAR* wide_end;
    char* ansi_end;
    char* ansi_copy;
    int wide_size;
    int ansi_size;

    if (DAT_004e6830 == 0) {
        if ((wide_env = GetEnvironmentStringsW()) != NULL) {
            DAT_004e6830 = ENV_API_WIDE;
        } else if ((ansi_env = GetEnvironmentStrings()) != NULL) {
            DAT_004e6830 = ENV_API_ANSI;
        } else {
            return NULL;
        }
    }

    if (DAT_004e6830 == ENV_API_WIDE) {
        if (wide_env == NULL && (wide_env = GetEnvironmentStringsW()) == NULL)
            return NULL;
        wide_end = wide_env;
        while (*wide_end != 0) {
            if (*++wide_end == 0)
                wide_end++;
        }
        wide_size = wide_end - wide_env + 1;
        ansi_size = WideCharToMultiByte(0, 0, wide_env, wide_size, NULL, 0, NULL, NULL);
        if (ansi_size == 0 || (ansi_copy = (char*)FUN_0042bae0(ansi_size)) == NULL) {
            FreeEnvironmentStringsW(wide_env);
            return NULL;
        }
        if (!WideCharToMultiByte(0, 0, wide_env, wide_size, ansi_copy, ansi_size, NULL, NULL)) {
            FUN_0042bb60(ansi_copy);
            ansi_copy = NULL;
        }
        FreeEnvironmentStringsW(wide_env);
        return ansi_copy;
    }

    if (DAT_004e6830 == ENV_API_ANSI) {
        if (ansi_env == NULL && (ansi_env = GetEnvironmentStrings()) == NULL)
            return NULL;
        ansi_end = ansi_env;
        while (*ansi_end != '\0') {
            if (*++ansi_end == '\0')
                ansi_end++;
        }
        ansi_size = ansi_end - ansi_env + 1;
        if ((ansi_copy = (char*)FUN_0042bae0(ansi_size)) == NULL) {
            FreeEnvironmentStringsA(ansi_env);
            return NULL;
        }
        memcpy(ansi_copy, ansi_env, ansi_size);
        FreeEnvironmentStringsA(ansi_env);
        return ansi_copy;
    }

    return NULL;
}
