#include <stdio.h>
#include <string.h>
#include "hexplore_types.h"

// @sym __imp__lstrcpyA@8 0x00595308
// @sym __imp__lstrcatA@8 0x005952e0

typedef struct Fun00423070Bank {
    char path[200];
    s32 handle;
    s32 *offsets;
    u8 unknown_d0[4];
    u8 loose_files;
    u8 unknown_d5[3];
} Fun00423070Bank;

__declspec(dllimport) char *__stdcall lstrcpyA(char *dest, const char *src);
__declspec(dllimport) char *__stdcall lstrcatA(char *dest, const char *src);
extern s32 DAT_004eaec0;
extern s32 DAT_004ea440;
extern Fun00423070Bank DAT_004ea450[];
extern char DAT_004eb160[];

extern s32 FUN_00406e40(const char *path, s32 mode);
extern s32 FUN_00406fc0(s32 handle, void *buffer, s32 size);
extern s32 FUN_004070d0(s32 handle, s32 offset, s32 origin);
extern s32 FUN_00407000(s32 handle);

// @hexplore 0x00423070
// src: EXE 0x00423070
/* Reads a span of the current bank's sample data, padding past its end with silence. */
s32 FUN_00423070(s32 index, u8 *buffer, s32 position, s32 size)
{
    u32 tag;
    s32 chunk_size;
    char path[200];
    char name[200];
    s32 file;
    s32 wave;
    s32 found;

    if (DAT_004ea450[DAT_004ea440].loose_files == 0) {
        file = FUN_00406e40(DAT_004ea450[DAT_004ea440].path, 1);
        if (file == -1) {
            return -1;
        }
        FUN_004070d0(file, DAT_004ea450[DAT_004ea440].offsets[index], 0);
        lstrcpyA(path, DAT_004eb160);
        FUN_00406fc0(file, name, 200);
        lstrcpyA(path, DAT_004eb160);
        lstrcatA(path, name);
        wave = FUN_00406e40(path, 1);
        if (wave == -1) {
            return -1;
        }
        FUN_00406fc0(wave, &tag, 4);
        if (tag == 0x46464952) {
            FUN_00406fc0(wave, &tag, 4);
            FUN_00406fc0(wave, &tag, 4);
            if (tag == 0x45564157) {
                found = 0;
                do {
                    FUN_00406fc0(wave, &tag, 4);
                    if (FUN_00406fc0(wave, &chunk_size, 4) == -1) {
                        break;
                    }
                    if (tag != 0x61746164) {
                        FUN_004070d0(wave, chunk_size, 1);
                    } else {
                        FUN_004070d0(wave, position, 1);
                        found = 1;
                    }
                } while (!found);
            }
        }
        FUN_00407000(file);
        if (position >= DAT_004eaec0) {
            memset(buffer, 0, size);
        } else if (size > DAT_004eaec0 - position) {
            FUN_00406fc0(wave, buffer, DAT_004eaec0 - position);
            memset(buffer + (DAT_004eaec0 - position), 0, size - (DAT_004eaec0 - position));
        } else {
            FUN_00406fc0(wave, buffer, size);
        }
        FUN_00407000(wave);
    } else {
        wave = DAT_004ea450[DAT_004ea440].handle;
        if (position >= DAT_004eaec0) {
            memset(buffer, 0, size);
        } else {
            FUN_004070d0(wave, DAT_004ea450[DAT_004ea440].offsets[index] + position + 0x16, 0);
            if (size > DAT_004eaec0 - position) {
                FUN_00406fc0(wave, buffer, DAT_004eaec0 - position);
                memset(buffer + (DAT_004eaec0 - position), 0, size - (DAT_004eaec0 - position));
            } else {
                FUN_00406fc0(wave, buffer, size);
            }
        }
    }
    return 0;
}
