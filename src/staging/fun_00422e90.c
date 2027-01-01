#include <windows.h>
#include "hexplore_types.h"

// @sym __imp__lstrcpyA@8 0x00595308
// @sym __imp__lstrcatA@8 0x005952e0

typedef struct Fun00422e90Bank {
    char path[200];
    s32 handle;
    s32* offsets;
    u8 unknown_d0[4];
    u8 loose_files;
    u8 unknown_d5[3];
} Fun00422e90Bank;

extern s32 DAT_004ea440;
extern Fun00422e90Bank DAT_004ea450[];
extern char DAT_004eb160[];

extern s32 FUN_00406e40(const char* path, s32 mode);
extern s32 FUN_00406fc0(s32 handle, void* buffer, s32 size);
extern s32 FUN_004070d0(s32 handle, s32 offset, s32 origin);
extern s32 FUN_00407000(s32 handle);

// @hexplore 0x00422e90
// src: EXE 0x00422e90
s32 FUN_00422e90(s32 index)
{
    u32 tag;
    s32 size;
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
                    if (FUN_00406fc0(wave, &size, 4) == -1) {
                        break;
                    }
                    if (tag != 0x61746164) {
                        FUN_004070d0(wave, size, 1);
                    } else {
                        found = 1;
                    }
                } while (!found);
            }
        }
        FUN_00407000(file);
        FUN_00407000(wave);
        return size;
    } else {
        file = DAT_004ea450[DAT_004ea440].handle;
        FUN_004070d0(file, DAT_004ea450[DAT_004ea440].offsets[index] + 0x12, 0);
        FUN_00406fc0(file, &size, 4);
    }
    return size;
}
